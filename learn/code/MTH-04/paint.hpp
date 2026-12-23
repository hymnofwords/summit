#pragma once
#include <vector>

// [region paint]
// How many squares of an m by n floor get each colour (row + column) % k.
inline std::vector<long long> paint_counts(int m, int n, int k) {
    std::vector<long long> count(k, 0);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) ++count[(i + j) % k];
    return count;
}
// [endregion]
