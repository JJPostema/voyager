#pragma once

#include <vector>
#include <array>
#include <cstdint>

struct ConvState {
    uint8_t shift = 0;
};

std::vector<uint8_t> convEncode(const std::vector<uint8_t>& inputBits);
std::vector<uint8_t> convDecode(const std::vector<uint8_t>& received);