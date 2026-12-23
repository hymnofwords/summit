#pragma once
#include <iostream>
#include <string>
#include <vector>
inline const std::vector<long long> office{4, 7, 2, 9, 5, 1, 8, 3};
inline std::string range(int lo, int hi) { return "[" + std::to_string(lo) + ", " + std::to_string(hi) + "]"; }
// Visit every node of an 8-element tree in level order.
template <class Fn> void level_order(int n, Fn fn) {
    struct Item { int k, lo, hi; };
    std::vector<Item> todo{{1, 0, n - 1}};
    for (std::size_t i = 0; i < todo.size(); ++i) {
        auto [k, lo, hi] = todo[i];
        fn(k, lo, hi);
        if (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            todo.push_back({2 * k, lo, mid});
            todo.push_back({2 * k + 1, mid + 1, hi});
        }
    }
}
