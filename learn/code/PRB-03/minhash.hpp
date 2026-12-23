#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>
#include "bloom.hpp"

// [region signature]
// For each of `slots` salted hashes, the smallest value over the set (the set must be non-empty).
inline std::vector<std::uint64_t> signature(const std::vector<int>& items, int slots, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::vector<std::uint64_t> low;
    for (int s = 0; s < slots; ++s) {
        std::uint64_t salt = rng(), best = std::numeric_limits<std::uint64_t>::max();
        for (int x : items) best = std::min(best, BloomFilter::mix(salt ^ static_cast<std::uint64_t>(x)));
        low.push_back(best);
    }
    return low;
}
// Fraction of slots that agree: an estimate of |A and B| / |A or B|.
inline double similarity(const std::vector<std::uint64_t>& a, const std::vector<std::uint64_t>& b) {
    int same = 0;
    for (std::size_t s = 0; s < a.size(); ++s) same += a[s] == b[s];
    return static_cast<double>(same) / static_cast<double>(a.size());
}
// [endregion]
