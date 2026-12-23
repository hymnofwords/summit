#pragma once
#include <array>
#include <bit>
#include <cstdint>
#include <vector>

// [region solve]
// A basis over GF(2): at most one kept number for each highest bit.
struct XorBasis {
    std::array<std::uint64_t, 64> pivot{};  // pivot[b] has highest bit b, or is 0
    int rank = 0;                           // how many numbers are kept

    // Cancel x with the kept numbers, from the top bit down.
    std::uint64_t reduce(std::uint64_t x) const {
        for (int b = 63; b >= 0; --b)
            if ((x >> b) & 1) x ^= pivot[b];  // XOR with 0 changes nothing
        return x;
    }

    // Returns true if x could not be built from the numbers already kept.
    bool insert(std::uint64_t x) {
        x = reduce(x);
        if (x == 0) return false;
        pivot[63 - std::countl_zero(x)] = x;  // its top bit has a free slot
        ++rank;
        return true;
    }

    bool contains(std::uint64_t x) const { return reduce(x) == 0; }
};
// [endregion]
