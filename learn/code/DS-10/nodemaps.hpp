#pragma once
#include <algorithm>
#include <climits>
#include <map>
#include <vector>

// [region maps]
struct MapTree {
    int size = 1;
    std::vector<std::map<int, int>> node;   // value -> how many copies in this node's range
    std::vector<int> a;                     // current array

    explicit MapTree(const std::vector<int>& start) : a(start) {
        while (size < static_cast<int>(a.size())) size *= 2;
        node.resize(2 * size);
        for (std::size_t i = 0; i < a.size(); ++i)
            for (int k = size + static_cast<int>(i); k >= 1; k /= 2) ++node[k][a[i]];
    }
    void set(int i, int v) {
        for (int k = size + i; k >= 1; k /= 2) {
            auto old = node[k].find(a[i]);
            if (--old->second == 0) node[k].erase(old);   // a zero entry would still be found
            ++node[k][v];
        }
        a[i] = v;
    }
// [endregion]
// [region ask]
    template <class F>
    void cover(int l, int r, F use) const {
        for (int lo = size + l, hi = size + r + 1; lo < hi; lo /= 2, hi /= 2) {
            if (lo % 2 == 1) use(node[lo++]);
            if (hi % 2 == 1) use(node[--hi]);
        }
    }
    int countEqual(int l, int r, int x) const {
        int total = 0;
        cover(l, r, [&](const std::map<int, int>& m) {
            auto it = m.find(x);                 // find, not m[x]: asking must not insert
            if (it != m.end()) total += it->second;
        });
        return total;
    }
    int smallestAtLeast(int l, int r, int x) const {   // INT_MAX when there is none
        int best = INT_MAX;
        cover(l, r, [&](const std::map<int, int>& m) {
            auto it = m.lower_bound(x);
            if (it != m.end()) best = std::min(best, it->first);
        });
        return best;
    }
};
// [endregion]
