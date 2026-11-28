#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

static inline uint64_t popcount64_swar(uint64_t x) {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    return (x * 0x0101010101010101ULL) >> 56;
}

size_t count_ones_swar(const uint64_t* data, size_t num_bits) {
    size_t total = 0;
    size_t full_words = num_bits / 64;

    for (size_t i = 0; i < full_words; ++i) {
        total += popcount64_swar(data[i]);
    }

    size_t rem_bits = num_bits % 64;
    if (rem_bits > 0) {
        uint64_t mask = (1ULL << rem_bits) - 1;
        total += popcount64_swar(data[full_words] & mask);
    }

    return total;
}

int main(void) {
    uint64_t data[2] = {
        0x00000000000000FULL, // 4 bits set (binary: ...1111)
        0x00000000000000FFULL  // 8 bits set (binary: ...11111111)
    };

    size_t num_bits = 70;
    size_t ones = count_ones_swar(data, num_bits);

    printf("Total set bits in %zu bits: %zu\n", num_bits, ones);
    return 0;
}
