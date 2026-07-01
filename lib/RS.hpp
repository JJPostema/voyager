#pragma once

#include <vector>
#include <array>
#include <cstdint>

#include "GF256.hpp"

using Poly = std::vector<GF256>;

constexpr int RS_N      { 255 };
constexpr int RS_K      { 223 };
constexpr int RS_PARITY { 32 };
constexpr int T         { 16 };     // Maximum number of errors to be corrected

GF256 evalPoly(const Poly& p, GF256 x);

class ReedSolomon255223 {
    public:
        ReedSolomon255223();

        std::array<GF256, RS_N> encodeRS(const std::array<GF256, RS_K>& msg);
        std::array<GF256, RS_K> decodeRS(const std::array<GF256, RS_N>& received);

    private:
        std::array<GF256, RS_PARITY + 1> generator;
};