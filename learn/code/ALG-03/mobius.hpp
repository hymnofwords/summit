#pragma once
#include <algorithm>
#include <vector>
#include "sos.hpp"
#include "count.hpp"

// [region inverse]
// Undo subset_sums: each round takes back exactly what that round added.
void subset_diff(std::vector<long long>& f) {
    for (std::size_t bit = 1; bit < f.size(); bit <<= 1)
        for (std::size_t mask = 0; mask < f.size(); ++mask)
            if (mask & bit) f[mask] -= f[mask ^ bit];
}
// [endregion]

// [region unions]
// ways[m] = non-empty groups of items whose OR is exactly m, mod MOD.
std::vector<long long> groups_by_union(int n, const std::vector<int>& items) {
    std::vector<long long> inside(std::size_t{1} << n, 0);
    for (int item : items) ++inside[item];
    subset_sums(inside);  // items that fit inside each mask
    std::vector<long long> ways(inside.size());
    for (std::size_t m = 0; m < ways.size(); ++m)
        ways[m] = (power_mod(2, inside[m]) - 1 + MOD) % MOD;  // union fits inside m
    subset_diff(ways);                                         // keep union exactly m
    for (auto& w : ways) w = (w % MOD + MOD) % MOD;
    return ways;
}
// [endregion]

// [region best]
// best[mask] becomes the largest value stored on any submask. No inverse exists.
void best_below(std::vector<long long>& best) {
    for (std::size_t bit = 1; bit < best.size(); bit <<= 1)
        for (std::size_t mask = 0; mask < best.size(); ++mask)
            if (mask & bit) best[mask] = std::max(best[mask], best[mask ^ bit]);
}
// [endregion]
