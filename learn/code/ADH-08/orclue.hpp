#pragma once
#include <vector>

// Numbers below 2^bits with clues x[u] OR x[v] = w. Find the largest such numbers.
struct OrClue { int u, v, w; };
// [region solve]
bool largest_values(int n, int bits, const std::vector<OrClue>& clues, std::vector<int>& x) {
    x.assign(n, (1 << bits) - 1);          // start with every bit on
    for (const auto& c : clues) {          // a 0 in w forces a 0 at both ends
        x[c.u] &= c.w;
        x[c.v] &= c.w;
    }
    for (const auto& c : clues)            // nothing else was forced, so just check
        if ((x[c.u] | x[c.v]) != c.w) return false;
    return true;
}
// [endregion]
