#pragma once
#include <utility>
#include <vector>

// [region solve]
// A hidden connected graph on vertices 0..n-1. anyEdge(a, b) answers whether some
// edge joins the two disjoint lists. Returns n - 1 real edges forming a tree.
template <class Ask>
std::vector<std::pair<int, int>> findTree(int n, Ask anyEdge) {
    std::vector<int> in{0}, out;
    for (int v = 1; v < n; ++v) out.push_back(v);
    std::vector<std::pair<int, int>> tree;
    // Halve a list known to touch `other` until one vertex is left.
    auto pick = [&](std::vector<int> list, const std::vector<int>& other) {
        while (list.size() > 1) {
            std::vector<int> half(list.begin(), list.begin() + list.size() / 2);
            if (anyEdge(half, other)) list = half;
            else list.erase(list.begin(), list.begin() + half.size());
        }
        return list[0];
    };
    while (!out.empty()) {                                      // connected: some edge leaves `in`
        int a = pick(in, out);                                  // an inside end of such an edge
        int b = pick(out, {a});                                 // an outside neighbour of a
        tree.push_back({a, b});
        in.push_back(b);
        std::erase(out, b);
    }
    return tree;
}
// [endregion]

inline int halvings(int size) {                                 // ceil(log2(size))
    int h = 0;
    for (int p = 1; p < size; p *= 2) ++h;
    return h;
}
inline long long findTreeLimit(int n) {
    long long total = 0;
    for (int t = 1; t < n; ++t) total += halvings(t) + halvings(n - t);
    return total;
}
