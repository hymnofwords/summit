#pragma once
#include <algorithm>
#include <vector>

// A permutation of 1..n with some entries erased (written 0). The erased values are
// put back in a uniformly random order. Expected number of inversions.
// [region solve]
double expected_inversions(const std::vector<int>& a) {
    int n = static_cast<int>(a.size());
    std::vector<bool> used(n + 1, false);
    for (int x : a) used[x] = true;
    std::vector<int> missing;  // sorted by construction
    for (int v = 1; v <= n; ++v)
        if (!used[v]) missing.push_back(v);
    int holes = static_cast<int>(missing.size());

    double total = holes * (holes - 1) / 4.0;  // hole with hole
    for (int i = 0; i < n; ++i)                // known with known
        for (int j = i + 1; j < n; ++j)
            if (a[i] && a[j] && a[i] > a[j]) total += 1;

    int holes_before = 0;
    for (int i = 0; i < n; ++i) {  // known with hole
        if (a[i] == 0) {
            ++holes_before;
            continue;
        }
        if (holes == 0) continue;
        int smaller = static_cast<int>(std::lower_bound(missing.begin(), missing.end(), a[i]) -
                                       missing.begin());
        int larger = holes - smaller;
        int holes_after = holes - holes_before;
        total += static_cast<double>(holes_before) * larger / holes;
        total += static_cast<double>(holes_after) * smaller / holes;
    }
    return total;
}
// [endregion]
