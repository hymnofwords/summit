#pragma once
#include <algorithm>
#include <utility>
#include <vector>

// [region labels]
// For each position: (longest rising run of choices ending here, longest falling one ending here).
// With distinct values no two positions can get the same pair.
inline std::vector<std::pair<int, int>> labels(const std::vector<int>& a) {
    std::vector<std::pair<int, int>> out(a.size(), {1, 1});
    for (std::size_t j = 0; j < a.size(); ++j)
        for (std::size_t i = 0; i < j; ++i) {
            if (a[i] < a[j]) out[j].first = std::max(out[j].first, out[i].first + 1);
            if (a[i] > a[j]) out[j].second = std::max(out[j].second, out[i].second + 1);
        }
    return out;
}
// [endregion]
