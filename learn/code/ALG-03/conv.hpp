#pragma once
#include <bit>
#include <utility>
#include <vector>
#include "mobius.hpp"
#include "super.hpp"

using Table = std::vector<long long>;

// [region or]
// c[k] = sum of a[i] * b[j] over all pairs with (i | j) == k.
Table or_convolution(Table a, Table b) {
    subset_sums(a);
    subset_sums(b);
    for (std::size_t m = 0; m < a.size(); ++m) a[m] *= b[m];  // pairs that fit inside m
    subset_diff(a);
    return a;
}
// [endregion]

// [region and]
void superset_diff(Table& f) {
    for (std::size_t bit = 1; bit < f.size(); bit <<= 1)
        for (std::size_t mask = 0; mask < f.size(); ++mask)
            if (!(mask & bit)) f[mask] -= f[mask | bit];
}

// c[k] = sum of a[i] * b[j] over all pairs with (i & j) == k.
Table and_convolution(Table a, Table b) {
    superset_sums(a);
    superset_sums(b);
    for (std::size_t m = 0; m < a.size(); ++m) a[m] *= b[m];  // pairs that both cover m
    superset_diff(a);
    return a;
}
// [endregion]

// [region walsh]
// Walsh-Hadamard transform: each pair (u, v) becomes (u + v, u - v).
void walsh(Table& f) {
    for (std::size_t bit = 1; bit < f.size(); bit <<= 1)
        for (std::size_t mask = 0; mask < f.size(); ++mask)
            if (!(mask & bit)) {
                long long u = f[mask], v = f[mask | bit];
                f[mask] = u + v;
                f[mask | bit] = u - v;
            }
}

// c[k] = sum of a[i] * b[j] over all pairs with (i ^ j) == k.
Table xor_convolution(Table a, Table b) {
    walsh(a);
    walsh(b);
    for (std::size_t m = 0; m < a.size(); ++m) a[m] *= b[m];
    walsh(a);  // the same transform, then divide by the size
    for (auto& x : a) x /= static_cast<long long>(a.size());
    return a;
}
// [endregion]

// [region subset]
// c[k] = sum of a[i] * b[j] over disjoint i, j with (i | j) == k. O(n^2 * 2^n).
Table subset_convolution(const Table& a, const Table& b) {
    std::size_t size = a.size();
    int n = std::countr_zero(size);
    std::vector<Table> left(n + 1, Table(size, 0)), right = left;
    for (std::size_t m = 0; m < size; ++m) {
        left[std::popcount(m)][m] = a[m];  // one layer per set size
        right[std::popcount(m)][m] = b[m];
    }
    for (int i = 0; i <= n; ++i) {
        subset_sums(left[i]);
        subset_sums(right[i]);
    }
    Table result(size, 0);
    for (int s = 0; s <= n; ++s) {
        Table layer(size, 0);
        for (int i = 0; i <= s; ++i)
            for (std::size_t m = 0; m < size; ++m) layer[m] += left[i][m] * right[s - i][m];
        subset_diff(layer);
        for (std::size_t m = 0; m < size; ++m)
            if (std::popcount(m) == s) result[m] = layer[m];  // sizes add up: disjoint
    }
    return result;
}
// [endregion]
