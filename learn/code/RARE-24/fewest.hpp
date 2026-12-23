#pragma once
#include <vector>
#include "geom.hpp"

// [region fewest]
// Fewest corner cameras that see every corner. n <= 20. O(2^n * n + n^3).
inline int fewest_cameras(const Polygon& P) {
    int n = (int)P.size();
    std::vector<int> view(n, 0);  // view[i]: the set of corners seen from corner i
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (sees(P, P[i], P[j])) view[i] |= 1 << j;
    std::vector<int> best(1 << n, n);  // best[S]: cameras needed to have seen exactly set S
    best[0] = 0;
    for (int seen = 0; seen < (1 << n); ++seen)
        for (int c = 0; c < n; ++c)
            best[seen | view[c]] = std::min(best[seen | view[c]], best[seen] + 1);
    return best[(1 << n) - 1];
}
// [endregion]
