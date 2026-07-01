#pragma once

#include <iostream>
#include <vector>
#include <array>

#include "RS.hpp"

std::vector<uint8_t> bytesToBits(const std::vector<uint8_t>& bytes);
std::vector<uint8_t> bitsToBytes(const std::vector<uint8_t>& bits);

std::vector<uint8_t> interleave(const std::vector<std::array<GF256, RS_N>>& codewords, int depth);

std::vector<std::array<GF256, RS_N>> deinterleave(const std::vector<uint8_t>& flat, int numWords, int depth);

std::vector<uint8_t> encodeChannel(const std::vector<uint8_t>& frame, ReedSolomon255223& rs, int chunkCount, int depth = 4);

std::vector<uint8_t> decodeChannel(const std::vector<uint8_t>& received, ReedSolomon255223& rs, int chunkCount, int depth = 4);