#include "stb_image.h"
#include "stb_image_write.h"

#include <iostream>
#include <array>
#include <cstdint>
#include <cmath>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>

#include "colour.hpp"

FilterResponse filterResponse(VoyagerFilter f) {
    switch (f) {
        case VoyagerFilter::Violet: return {0.05, 0.10, 0.85, 1.0};
        case VoyagerFilter::Blue:   return {0.05, 0.25, 0.70, 1.0};
        case VoyagerFilter::Green:  return {0.10, 0.75, 0.15, 1.0};
        case VoyagerFilter::Orange: return {0.75, 0.23, 0.02, 1.0}; 
    }
    return {0, 0, 0, 1};
}

std::vector<RGB> loadImageRGB(const std::string& path, int& width, int& height) {
    int channels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 3);
    if (!data) {
        throw std::runtime_error("Failed to load image: " + path);
    }

    std::vector<RGB> pixels(static_cast<size_t>(width) * height);
    for (size_t i = 0; i < pixels.size(); ++i) {
        pixels[i] = RGB{
            data[i * 3 + 0],
            data[i * 3 + 1],
            data[i * 3 + 2]
        };
    }

    stbi_image_free(data);
    return pixels;
}

std::vector<uint8_t> simulateFilteredFrame(const std::vector<RGB>& trueImage, VoyagerFilter filt) {
    FilterResponse resp = filterResponse(filt);
    std::vector<uint8_t> frame(trueImage.size());

    for (size_t i = 0; i < trueImage.size(); ++i) {
        double lum = resp.rw * trueImage[i].r
                   + resp.gw * trueImage[i].g
                   + resp.bw * trueImage[i].b;
        lum *= resp.gain;
        frame[i] = static_cast<uint8_t>(std::clamp(lum, 0.0, 255.0));
    }
    return frame;
}

std::vector<uint8_t> recombineToRGB(
    const std::vector<uint8_t>& orangeFrame,
    const std::vector<uint8_t>& greenFrame,
    const std::vector<uint8_t>& blueFrame,
    const std::vector<uint8_t>& violetFrame)
{
    size_t numPixels = orangeFrame.size();
    std::vector<uint8_t> out(numPixels * 3);

    for (size_t i = 0; i < numPixels; ++i) {
        double b = 0.7 * blueFrame[i] + 0.3 * violetFrame[i];
        out[i * 3 + 0] = orangeFrame[i] * 0.2;
        out[i * 3 + 1] = greenFrame[i];
        out[i * 3 + 2] = static_cast<uint8_t>(std::clamp(b, 0.0, 255.0));
    }
    return out;
}

void saveImageRGB(const std::string& path,
                  const std::vector<uint8_t>& pixels,
                  int width, int height)
{
    int result = stbi_write_jpg(path.c_str(), width, height, 3, pixels.data(), 95);
    if (!result)
        throw std::runtime_error("Failed to save image: " + path);
}