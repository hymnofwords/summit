#pragma once
#include <vector>
#include "basis.hpp"

// [region reduced]
// Clear every pivot bit from all the other kept numbers, then list them by pivot.
std::vector<std::uint64_t> reduced_basis(XorBasis basis) {
    for (int low = 0; low < 64; ++low)
        for (int high = low + 1; high < 64; ++high)
            if ((basis.pivot[high] >> low) & 1) basis.pivot[high] ^= basis.pivot[low];
    std::vector<std::uint64_t> rows;
    for (std::uint64_t v : basis.pivot)
        if (v) rows.push_back(v);  // smallest pivot first
    return rows;
}
// [endregion]

// [region kth]
// k counts from 0 and must be below 2^rows.size(). Value number 0 is 0.
std::uint64_t kth_smallest(const std::vector<std::uint64_t>& rows, std::uint64_t k) {
    std::uint64_t value = 0;
    for (std::size_t i = 0; i < rows.size(); ++i)
        if ((k >> i) & 1) value ^= rows[i];
    return value;
}

// How many buildable values are smaller than x.
std::uint64_t count_below(const std::vector<std::uint64_t>& rows, std::uint64_t x) {
    std::uint64_t k = 0;  // largest index found so far with a value below x
    for (int i = static_cast<int>(rows.size()) - 1; i >= 0; --i)
        if (kth_smallest(rows, k | (1ULL << i)) < x) k |= 1ULL << i;
    return kth_smallest(rows, k) < x ? k + 1 : 0;
}
// [endregion]
