#include <iostream>

#include "GF256.hpp"

uint16_t clmul8(uint8_t a, uint8_t b) {
    uint16_t result = 0;

    for (int i = 0; i < 8; i++) {
        if (b & (1 << i)) {
            result ^= (uint16_t)a << i;
        }
    }

    return result;
}

uint8_t reduce(uint16_t x) {
    for (int i = 15; i >= 8; i--) {
        if (x & (1 << i)) {
            x ^= (1 << i);
            x ^= (0x11D << (i - 8));
        }
    }
    return (uint8_t)x;
}

GF256::GF256(uint8_t v) : val(v) {}

GF256 GF256::pow(int n) const {
    GF256 r = GF256(1);
    GF256 base = *this;

    for (int i = 0; i < n; i++) {
        r = r * base;
    }

    return r;
}

GF256 GF256::inverse() const {
    if (val == 0) {
        throw std::invalid_argument("The zero element has no inverse!");
    }
    return this -> pow(254);
}

GF256 operator+(GF256 a, GF256 b) {
    return GF256(a.val ^ b.val);
}

GF256 operator*(GF256 a, GF256 b) {
    return GF256(reduce(clmul8(a.val, b.val)));
}

GF256 operator/(GF256 a, GF256 b) {
    return a * b.inverse();
}

bool GF256::operator==(const GF256& other) const { return val == other.val; };
bool GF256::operator!=(const GF256& other) const { return !(*this == other); };

void GF256::print() const {
    if (val == 0) {
        std::cout << "0" << std::endl;
        return;
    }

    bool first = true;

    for (int i = 0; i < 8; i++) {
        if (val & (1 << i)) {
            if (!first) std::cout << " + ";

            if          (i == 0) std::cout << "1";
            else if     (i == 1) std::cout << "x";
            else        std::cout << "x^" << i;

            first = false;
        }
    }

    std::cout << std::endl;
}