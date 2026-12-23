#pragma once
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

// [region select]
// k-th smallest (k counts from 0). Three-way split, so repeated values cost nothing extra.
inline int kth_smallest(std::vector<int> a, int k, std::mt19937& rng) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (true) {
        int pivot = a[std::uniform_int_distribution<int>(lo, hi)(rng)];
        int less = lo, i = lo, greater = hi;  // [lo, less) < pivot, [less, i) == pivot, (greater, hi] > pivot
        while (i <= greater) {
            if (a[i] < pivot) std::swap(a[less++], a[i++]);
            else if (a[i] > pivot) std::swap(a[i], a[greater--]);
            else ++i;
        }
        if (k < less) hi = less - 1;
        else if (k > greater) lo = greater + 1;
        else return pivot;
    }
}
// [endregion]

// [region shuffle]
// Every one of the n! orders is equally likely (Fisher-Yates).
inline void shuffle_items(std::vector<int>& a, std::mt19937& rng) {
    for (int i = static_cast<int>(a.size()) - 1; i > 0; --i)
        std::swap(a[i], a[std::uniform_int_distribution<int>(0, i)(rng)]);
}
// [endregion]
