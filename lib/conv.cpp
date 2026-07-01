#include <vector>
#include <array>
#include <limits>
#include <cstdint>

#include "conv.hpp"

// Extracts the i-th bit
static inline uint8_t bit(uint8_t x, int i) {
    return (x >> i) & 1;
}

std::vector<uint8_t> convEncode(const std::vector<uint8_t>& inputBits) {
    ConvState st;

    std::vector<uint8_t> output;

    auto encodeBit = [&](uint8_t ubit) {
        st.shift = ((st.shift << 1) | (ubit & 1)) & 0x7F;

        // Taps
        uint8_t x0 = bit(st.shift, 0);
        uint8_t x1 = bit(st.shift, 1);
        uint8_t x3 = bit(st.shift, 3);
        uint8_t x4 = bit(st.shift, 4);
        uint8_t x5 = bit(st.shift, 5);
        uint8_t x6 = bit(st.shift, 6);

        uint8_t y1 = x0 ^ x3 ^ x4 ^ x5 ^ x6;
        uint8_t y2 = x0 ^ x1 ^ x3 ^ x4 ^ x6;

        uint8_t symbol = (y1 << 1) | y2;
        output.push_back(symbol);
    };

    for (auto b : inputBits) {
        encodeBit(b);
    }

    return output;
}

static inline uint8_t encodeFromState(uint8_t state6, uint8_t inputBit) {
    uint8_t s = ((state6 << 1) | inputBit) & 0x7F;

    uint8_t x0 = bit(s, 0);
    uint8_t x1 = bit(s, 1);
    uint8_t x3 = bit(s, 3);
    uint8_t x4 = bit(s, 4);
    uint8_t x5 = bit(s, 5);
    uint8_t x6 = bit(s, 6);

    uint8_t y1 = x0 ^ x3 ^ x4 ^ x5 ^ x6;
    uint8_t y2 = x0 ^ x1 ^ x3 ^ x4 ^ x6;

    return (y1 << 1) | y2;
}

std::vector<uint8_t> convDecode(const std::vector<uint8_t>& received) {
    const int STATES = 64;
    const int INF = std::numeric_limits<int>::max() / 4;

    std::vector<std::array<int, STATES>> metric;
    std::vector<std::array<uint8_t, STATES>> prevState;
    std::vector<std::array<uint8_t, STATES>> prevBit;

    metric.push_back({});
    prevState.push_back({});
    prevBit.push_back({});

    auto &m0 = metric[0];
    for (int s = 0; s < STATES; s++) m0[s] = INF;
    m0[0] = 0; // start state = 000000

    int T = received.size();

    for (int t = 0; t < T; t++) {
        metric.push_back({});
        prevState.push_back({});
        prevBit.push_back({});

        auto &m = metric[t + 1];
        auto &ps = prevState[t + 1];
        auto &pb = prevBit[t + 1];

        for (int s = 0; s < STATES; s++) {
            m[s] = INF;
        }

        uint8_t rx = received[t];

        for (int s = 0; s < STATES; s++) {
            int curMetric = metric[t][s];
            if (curMetric >= INF) continue;

            for (uint8_t b = 0; b <= 1; b++) {
                uint8_t nextState = ((s << 1) | b) & 0x3F;

                uint8_t expected = encodeFromState(s, b);

                uint8_t diff = expected ^ rx;
                int dist = (diff & 1) + ((diff >> 1) & 1);

                int newMetric = curMetric + dist;

                if (newMetric < m[nextState]) {
                    m[nextState] = newMetric;
                    ps[nextState] = s;
                    pb[nextState] = b;
                }
            }
        }
    }

    // traceback
    int bestState = 0;
    int bestMetric = metric[T][0];

    for (int s = 1; s < STATES; s++) {
        if (metric[T][s] < bestMetric) {
            bestMetric = metric[T][s];
            bestState = s;
        }
    }

    std::vector<uint8_t> decoded(T);

    for (int t = T; t > 0; t--) {
        decoded[t - 1] = prevBit[t][bestState];
        bestState = prevState[t][bestState];
    }

    return decoded;
}