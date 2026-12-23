#pragma once
#include <algorithm>
#include <climits>
#include "cards.hpp"

// [region prefix]
struct Prefix {
    long long sum = 0;
    long long top = LLONG_MIN / 4;   // largest sum of a non-empty prefix; this value means "none"
    static Prefix item(long long v) { return {v, v}; }
    static Prefix merge(const Prefix& a, const Prefix& b) {
        return {a.sum + b.sum, std::max(a.top, a.sum + b.top)};
    }
};

// Smallest i with a[0] + ... + a[i] >= target, or -1. Values may be negative.
inline int firstReaching(const CardTree<Prefix>& tree, long long target) {
    if (tree.node[1].top < target) return -1;
    int k = 1;
    while (k < tree.size) {
        const Prefix& left = tree.node[2 * k];
        if (left.top >= target) {
            k = 2 * k;
        } else {
            target -= left.sum;   // the left half is behind us now
            k = 2 * k + 1;
        }
    }
    return k - tree.size;
}
// [endregion]

// [region block]
// Smallest start of `want` (>= 1) consecutive free seats, or -1.
inline int firstBlock(const CardTree<Run>& tree, int want) {
    if (tree.node[1].best < want) return -1;
    int k = 1, lo = 0, width = tree.size;
    while (width > 1) {
        const Run& left = tree.node[2 * k];
        const Run& right = tree.node[2 * k + 1];
        width /= 2;
        if (left.best >= want) {
            k = 2 * k;                                   // starts and ends on the left
        } else if (left.suf + right.pre >= want) {
            return lo + width - left.suf;                // straddles the middle
        } else {
            k = 2 * k + 1;                               // lies inside the right half
            lo += width;
        }
    }
    return lo;
}
// [endregion]
