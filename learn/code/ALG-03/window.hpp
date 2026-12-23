#pragma once
#include <utility>
#include "basis.hpp"

// [region window]
// A basis that prefers newer numbers. when[b] says which position pivot[b] is from.
struct LatestBasis {
    std::array<std::uint64_t, 64> pivot{};
    std::array<int, 64> when{};
    void insert(std::uint64_t x, int t) {
        for (int b = 63; b >= 0; --b) {
            if (!((x >> b) & 1)) continue;
            if (!pivot[b]) { pivot[b] = x; when[b] = t; return; }
            if (t > when[b]) { std::swap(x, pivot[b]); std::swap(t, when[b]); }
            x ^= pivot[b];  // the older of the two is carried down
        }
    }
    // Largest subset XOR using only positions l..(last inserted).
    std::uint64_t max_from(int l) const {
        std::uint64_t best = 0;
        for (int b = 63; b >= 0; --b)
            if (pivot[b] && when[b] >= l && (best ^ pivot[b]) > best) best ^= pivot[b];
        return best;
    }
};
// [endregion]
