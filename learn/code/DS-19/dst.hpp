#pragma once
#include <bit>
#include <vector>
#include "fn.hpp"

// Fixed booths, one combined booth for any range in one combination. 0-based, inclusive.
struct DisjointSparse {
    std::vector<Fn> a;
    std::vector<std::vector<Fn>> level;

    // [region build]
    explicit DisjointSparse(std::vector<Fn> v) : a(std::move(v)) {
        const int n = int(a.size());
        for (int h = 0; (1 << h) < n; ++h) {
            level.emplace_back(a);
            std::vector<Fn>& row = level.back();
            for (int mid = 1 << h; mid < n; mid += 2 << h) {
                for (int i = mid - 2; i >= mid - (1 << h); --i) row[i] = then(a[i], row[i + 1]);      // towards the wall
                for (int i = mid + 1; i < n && i < mid + (1 << h); ++i) row[i] = then(row[i - 1], a[i]);
            }
        }
    }
    // [endregion]

    // [region get]
    Fn get(int l, int r) const {
        if (l == r) return a[std::size_t(l)];
        const int h = std::bit_width(unsigned(l ^ r)) - 1;   // highest bit where l and r differ
        return then(level[h][l], level[h][r]);
    }
    // [endregion]
};
