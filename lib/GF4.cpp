#include <iostream>

static uint8_t clmul8(uint8_t a, uint8_t b) {
    uint8_t result = 0;

    for (int i = 0; i < 2; i++) {
        if (b & (1 << i)) {
            result ^= (uint8_t)a << i;
        }
    }

    return result;
}

static uint8_t reduce(uint8_t x) {
    if (x & (1 << 2)) { // if x^2 is present
        x ^= (1 << 2);  // remove x^2 = x + 1
        x ^= (1 << 1);  // add x
        x ^= (1 << 0);  // add 1
    }
    return (uint8_t)x;
}

struct GF4 {
    uint8_t val {};
    explicit GF4(uint8_t v = 0) {
        if (v > 3) throw std::invalid_argument("GF4 elements must be 0, 1, 2, or 3.");
        val = static_cast<uint8_t>(v);
    }

    // In finite fields of characteristic 2, addition is the same as subtraction.
    friend GF4 operator+(GF4 a, GF4 b) {
        return GF4(a.val ^ b.val);
    }

    friend GF4 operator*(GF4 a, GF4 b) {
        uint16_t prod = clmul8(a.val, b.val);
        return GF4(reduce(prod));
    }

    void print() const {
        const char* names[] = {"0", "1", "x", "x + 1"};
        std::cout << names[val] << std::endl;
    }
};