#include <vector>
#include <array>
#include <limits>
#include <cstdint>

#include "RS.hpp"
#include "GF256.hpp"

using Poly = std::vector<GF256>;

GF256 evalPoly(const Poly& p, GF256 x) {
    GF256 res(0);
    GF256 pow(1);

    for (auto c : p) {
        res = res + c * pow;
        pow = pow * x;
    }

    return res;
}

ReedSolomon255223::ReedSolomon255223() {
    std::array<GF256, RS_PARITY + 1> g;
    g.fill(GF256(0));
    g[0] = GF256(1);

    // Primitive element alpha = 2 = x
    GF256 alpha(2);
    GF256 root(1);

    for (int i = 0; i < RS_PARITY; i++) {
        std::array<GF256, RS_PARITY + 1> next;
        next.fill(GF256(0));

        for (int j = 0; j < RS_PARITY; j++) {
            next[j] = next[j] + g[j] * root;
        }
        for (int j = 0; j < RS_PARITY + 1; j++) {
            next[j] = next[j] + g[j];
        }

        g = next;
        root = root * alpha;
    }

    generator = g;
}

std::array<GF256, RS_N> ReedSolomon255223::encodeRS(const std::array<GF256, RS_K>& msg){
    std::array<GF256, RS_N> out;
    Poly m{msg.begin(), msg.end()};
    for (int i = 0; i < RS_N; i++){
        out[i] = evalPoly(m, GF256(i + 1));
    }
    return out;
}

std::array<GF256, RS_K> ReedSolomon255223::decodeRS(const std::array<GF256, RS_N>& recv) {
    constexpr int N = RS_N;        // 255
    constexpr int K = RS_K;        // 223
    constexpr int T = (N - K) / 2; // max correctable errors (16)

    const int numQ = K + T;
    const int numE = T;
    const int numUnknowns = numQ + numE;

    std::vector<std::vector<GF256>> A(N, std::vector<GF256>(numUnknowns + 1, GF256(0)));

    for (int i = 0; i < N; ++i) {
        GF256 x = GF256(i + 1);
        GF256 r = recv[i];

        std::vector<GF256> xpow(numUnknowns + 1);
        xpow[0] = GF256(1);
        for (int p = 1; p <= numUnknowns; ++p) xpow[p] = xpow[p - 1] * x;

        for (int j = 0; j < numQ; ++j) A[i][j] = xpow[j];
        for (int j = 0; j < numE; ++j) A[i][numQ + j] = r * xpow[j];
        A[i][numUnknowns] = r * xpow[T];
    }

    // Gauss-Jordan elimination over GF256
    std::vector<int> pivotRow(numUnknowns, -1);
    int row = 0;
    for (int col = 0; col < numUnknowns && row < N; ++col) {
        int sel = -1;
        for (int r = row; r < N; ++r) {
            if (!(A[r][col] == GF256(0))) { sel = r; break; }
        }
        if (sel == -1) continue;
        std::swap(A[sel], A[row]);

        GF256 inv = A[row][col].inverse();
        for (int c = col; c <= numUnknowns; ++c) A[row][c] = A[row][c] * inv;

        for (int r = 0; r < N; ++r) {
            if (r == row) continue;
            GF256 factor = A[r][col];
            if (factor == GF256(0)) continue;
            for (int c = col; c <= numUnknowns; ++c)
                A[r][c] = A[r][c] + factor * A[row][c];
        }
        pivotRow[col] = row;
        ++row;
    }

    std::vector<GF256> sol(numUnknowns, GF256(0));
    for (int col = 0; col < numUnknowns; ++col)
        if (pivotRow[col] != -1) sol[col] = A[pivotRow[col]][numUnknowns];

    // Assemble Q(x) and monic E(x)
    Poly Q(sol.begin(), sol.begin() + numQ);
    Poly E(sol.begin() + numQ, sol.end());
    E.push_back(GF256(1)); // x^T term

    // Polynomial division Q(x) / E(x): exact, remainder discarded
    Poly remainder = Q;
    remainder.resize(numQ, GF256(0));
    std::array<GF256, K> msg{};
    Poly quotient(K, GF256(0));

    for (int d = numQ - 1; d >= T; --d) {
        GF256 coeff = remainder[d];
        int qi = d - T;
        if (qi < K) quotient[qi] = coeff;
        if (!(coeff == GF256(0))) {
            for (int j = 0; j <= T; ++j)
                remainder[d - T + j] = remainder[d - T + j] + coeff * E[j];
        }
    }

    for (int i = 0; i < K; ++i) msg[i] = quotient[i];
    return msg;
}