#pragma once
#include <algorithm>
#include <bitset>
#include <utility>
#include <vector>

// [region split]
constexpr int LIMIT = 100001;                      // targets 0 .. 100000
struct Bundle { int weight, kind, pieces; };

// c copies of one weight become bundles of 1, 2, 4, ... copies and one leftover.
inline std::vector<Bundle> split(const std::vector<std::pair<int, int>>& kinds, int target) {
    std::vector<Bundle> bundles;
    for (int i = 0; i < static_cast<int>(kinds.size()); ++i) {
        auto [weight, copies] = kinds[i];
        for (int size = 1; copies > 0; size *= 2) {
            int take = std::min(size, copies);
            copies -= take;
            if (1LL * weight * take <= target) bundles.push_back({weight * take, i, take});
        }
    }
    return bundles;
}
// [endregion]

// [region best]
struct Best { int total; std::vector<int> used; };  // used[i] = copies of kind i

// The largest total <= target that the copies can make, with one way to make it.
inline Best best_total(const std::vector<std::pair<int, int>>& kinds, int target) {
    std::vector<Bundle> bundles = split(kinds, target);
    static std::bitset<LIMIT> can, fresh;
    std::vector<int> first(target + 1, -1);         // the bundle that first reached each total
    can.reset();
    can[0] = 1;
    for (int b = 0; b < static_cast<int>(bundles.size()); ++b) {
        fresh = (can << bundles[b].weight) & ~can;  // totals that are new with this bundle
        for (std::size_t s = fresh._Find_first(); s <= static_cast<std::size_t>(target); s = fresh._Find_next(s))
            first[s] = b;
        can |= fresh;
    }
    Best best{target, std::vector<int>(kinds.size(), 0)};
    while (!can[best.total]) --best.total;
    for (int s = best.total; s > 0; s -= bundles[first[s]].weight)
        best.used[bundles[first[s]].kind] += bundles[first[s]].pieces;
    return best;
}
// [endregion]

// [region count]
// How many different positive totals can the copies make?
inline int count_totals(const std::vector<std::pair<int, int>>& kinds) {
    static std::bitset<LIMIT> can;
    can.reset();
    can[0] = 1;
    for (const Bundle& b : split(kinds, LIMIT - 1)) can |= can << b.weight;
    return static_cast<int>(can.count()) - 1;
}
// [endregion]
