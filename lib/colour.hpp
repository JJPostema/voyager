#pragma once

#include <iostream>
#include <array>
#include <cstdint>
#include <cmath>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>

struct RGB { 
    uint8_t r, g, b;
};

struct FilterResponse {
    double rw, gw, bw; 
    double gain;
};

enum class VoyagerFilter {
    Violet, Blue, Green, Orange
};

constexpr std::array<VoyagerFilter, 4> allFilters = {
    VoyagerFilter::Violet,
    VoyagerFilter::Blue,
    VoyagerFilter::Green,
    VoyagerFilter::Orange
};

inline FilterResponse filterResponse(VoyagerFilter f);

std::vector<RGB> loadImageRGB(const std::string& path, int& width, int& height);

std::vector<uint8_t> simulateFilteredFrame(const std::vector<RGB>& trueImage, VoyagerFilter filt);

std::vector<uint8_t> recombineToRGB(
    const std::vector<uint8_t>& orangeFrame,
    const std::vector<uint8_t>& greenFrame,
    const std::vector<uint8_t>& blueFrame,
    const std::vector<uint8_t>& violetFrame
);

void saveImageRGB(const std::string& path, const std::vector<uint8_t>& pixel, int width, int height);