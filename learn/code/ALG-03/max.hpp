#pragma once
#include <algorithm>
#include "basis.hpp"

// [region solve]
// Largest value of start XOR (XOR of any chosen kept numbers).
std::uint64_t max_xor(const XorBasis& basis, std::uint64_t start = 0) {
    std::uint64_t best = start;
    for (int b = 63; b >= 0; --b)  // highest bit first
        best = std::max(best, best ^ basis.pivot[b]);
    return best;
}
// [endregion]
