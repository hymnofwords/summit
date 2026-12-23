#pragma once
#include <vector>

// [region solve]
// total[mask] becomes the sum of f over every mask that contains it.
void superset_sums(std::vector<long long>& f) {
    for (std::size_t bit = 1; bit < f.size(); bit <<= 1)
        for (std::size_t mask = 0; mask < f.size(); ++mask)
            if (!(mask & bit)) f[mask] += f[mask | bit];  // add the half with this bit
}
// [endregion]

// [region count]
// For n-bit items: how many items contain all bits of want?
std::vector<long long> items_containing(int n, const std::vector<int>& items) {
    std::vector<long long> count(std::size_t{1} << n, 0);
    for (int item : items) ++count[item];  // exact masks first
    superset_sums(count);
    return count;
}
// [endregion]
