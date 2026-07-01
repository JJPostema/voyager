#include <iostream>
#include <vector>
#include <random>

#include "error.hpp"

void simulateBurstErrors(std::vector<uint8_t>& bits, int numBursts, int burstLen) {
    std::mt19937 rng(67);
    std::uniform_int_distribution<int> pos(0, bits.size() - burstLen);
    
    for (int b = 0; b < numBursts; ++b) {
        int start = pos(rng);
        for (int i = start; i < start + burstLen; ++i)
            bits[i] ^= 1;
    }
}