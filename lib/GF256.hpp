#pragma once

#include <cstdint>

uint16_t clmul8(uint8_t a, uint8_t b);
uint8_t reduce(uint16_t x);

struct GF256 {
    uint8_t val{};

    explicit GF256(uint8_t v = 0);
    explicit operator uint8_t() const { return val; }

    GF256 pow(int n) const;
    GF256 inverse() const;

    friend GF256 operator+(GF256 a, GF256 b);
    friend GF256 operator*(GF256 a, GF256 b);
    friend GF256 operator/(GF256 a, GF256 b);
    bool operator==(const GF256& other) const;
    bool operator!=(const GF256& other) const;

    void print() const;
};