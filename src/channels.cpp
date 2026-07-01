#include <iostream>
#include <vector>

#include "channels.hpp"
#include "RS.hpp"
#include "conv.hpp"

std::vector<uint8_t> bytesToBits(const std::vector<uint8_t>& bytes) {
    std::vector<uint8_t> bits;
    bits.reserve(bytes.size() * 8);
    for (uint8_t byte : bytes)
        for (int i = 7; i >= 0; --i)
            bits.push_back((byte >> i) & 1);
    return bits;
}

std::vector<uint8_t> bitsToBytes(const std::vector<uint8_t>& bits) {
    std::vector<uint8_t> bytes(bits.size() / 8, 0);
    for (size_t i = 0; i < bytes.size(); ++i)
        for (int j = 0; j < 8; ++j)
            bytes[i] |= bits[i * 8 + j] << (7 - j);
    return bytes;
}

std::vector<uint8_t> interleave(const std::vector<std::array<GF256, RS_N>>& codewords, int depth) {
    int numWords = codewords.size();
    std::vector<uint8_t> out(numWords * RS_N);
    for (int i = 0; i < numWords; ++i)
        for (int j = 0; j < RS_N; ++j)
            out[(j * depth + i % depth) * (numWords / depth) + i / depth] 
                = static_cast<uint8_t>(codewords[i][j]);
    return out;
}

std::vector<std::array<GF256, RS_N>> deinterleave(const std::vector<uint8_t>& flat, int numWords, int depth) {
    std::vector<std::array<GF256, RS_N>> codewords(numWords);
    for (int i = 0; i < numWords; ++i)
        for (int j = 0; j < RS_N; ++j)
            codewords[i][j] = GF256(flat[(j * depth + i % depth) * (numWords / depth) + i / depth]);
    return codewords;
}

std::vector<uint8_t> encodeChannel(const std::vector<uint8_t>& frame,
                                    ReedSolomon255223& rs, int chunkCount, int depth) {
    std::vector<std::array<GF256, RS_N>> codewords;
    codewords.reserve(chunkCount);
    for (int c = 0; c < chunkCount; ++c) {
        std::array<GF256, RS_K> chunk{};
        for (int i = 0; i < RS_K; ++i) {
            size_t idx = c * RS_K + i;
            chunk[i] = GF256(idx < frame.size() ? frame[idx] : 0);
        }
        codewords.push_back(rs.encodeRS(chunk));
    }

    auto interleaved = interleave(codewords, depth);
    auto bits        = bytesToBits(interleaved);
    return convEncode(bits);
}

std::vector<uint8_t> decodeChannel(const std::vector<uint8_t>& received,
                                    ReedSolomon255223& rs, int chunkCount, int depth) {
    auto bits        = convDecode(received);
    auto interleaved = bitsToBytes(bits);
    auto codewords   = deinterleave(interleaved, chunkCount, depth);

    std::vector<uint8_t> frame;
    frame.reserve(chunkCount * RS_K);
    for (auto& cw : codewords) {
        auto decoded = rs.decodeRS(cw);
        for (int i = 0; i < RS_K; ++i)
            frame.push_back(static_cast<uint8_t>(decoded[i]));
    }
    return frame;
}