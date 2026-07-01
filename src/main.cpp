#include <iostream>
#include <vector>
#include <random>

#include "GF256.hpp"
#include "conv.hpp"
#include "RS.hpp"
#include "colour.hpp"
#include "error.hpp"
#include "channels.hpp"

int main(void) {
    int width  { 0 };
    int height { 0 };
    std::vector<RGB> trueImage = loadImageRGB("neptune.jpg", width, height);

    int pixel_count { width * height };
    int chunk_count { pixel_count / RS_K + 1 };

    ReedSolomon255223 rs;

    // Simulation of colour-filtered imaging
    std::array<std::vector<uint8_t>, 4> colourFrame;
    for (VoyagerFilter filt : allFilters)
        colourFrame[static_cast<size_t>(filt)] = simulateFilteredFrame(trueImage, filt);

    // Encoding
    std::array<std::vector<uint8_t>, 4> transmitted;
    for (int f = 0; f < 4; ++f) {
        std::cout << "Encoding channel " << f << " of 4." << std::endl;
        transmitted[f] = encodeChannel(colourFrame[f], rs, chunk_count);
    }
    // Erroneous propagation of information
    for (int f = 0; f < 4; ++f) {
        simulateBurstErrors(transmitted[f], 200, 200);
    }

    // Decoding
    std::array<std::vector<uint8_t>, 4> recovered;
    for (int f = 0; f < 4; ++f) {
        std::cout << "Decoding channel " << f << " of 4." << std::endl;
        recovered[f] = decodeChannel(transmitted[f], rs, chunk_count);
        recovered[f].resize(pixel_count); // trim padding
    }

    // Final colour recombination
    auto result = recombineToRGB(recovered[3], recovered[2], recovered[1], recovered[0]);
    saveImageRGB("final.jpg", result, width, height);

    return 0;
}