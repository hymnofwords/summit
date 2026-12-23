#pragma once
#include <vector>

// [region slow]
// For every mask, add f over all its submasks, one at a time. About 3^n steps.
std::vector<long long> subset_sums_slow(const std::vector<long long>& f) {
    std::vector<long long> total(f.size(), 0);
    for (std::size_t mask = 0; mask < f.size(); ++mask)
        for (std::size_t sub = mask;; sub = (sub - 1) & mask) {
            total[mask] += f[sub];
            if (sub == 0) break;
        }
    return total;
}
// [endregion]

// [region fast]
// Same answers in n * 2^n steps. f.size() must be a power of two.
void subset_sums(std::vector<long long>& f) {
    for (std::size_t bit = 1; bit < f.size(); bit <<= 1)  // one dimension per round
        for (std::size_t mask = 0; mask < f.size(); ++mask)
            if (mask & bit) f[mask] += f[mask ^ bit];     // add the half without this bit
}
// [endregion]
