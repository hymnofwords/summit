#pragma once
#include "basis.hpp"

// [region merge]
// Everything buildable from a, from b, or by mixing the two.
XorBasis merged(XorBasis a, const XorBasis& b) {
    for (std::uint64_t v : b.pivot)
        if (v) a.insert(v);  // at most 64 insertions of 64 steps each
    return a;
}

// Dimension of the values buildable from both a and b.
int shared_rank(const XorBasis& a, const XorBasis& b) {
    return a.rank + b.rank - merged(a, b).rank;
}
// [endregion]
