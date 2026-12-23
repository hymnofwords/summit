#include <algorithm>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
#include "gomory_hu.hpp"
#include "read.hpp"

// [region sum]
int find(std::vector<int>& up, int x) {
    while (up[x] != x) x = up[x] = up[up[x]];
    return x;
}

// Sum of the minimum cut over all unordered pairs.
long long sum_over_pairs(const CutTree& tree) {
    int n = (int)tree.parent.size();
    std::vector<std::pair<long long, int>> order;
    for (int v = 1; v < n; ++v) order.push_back({tree.value[v], v});
    std::sort(order.rbegin(), order.rend());  // strongest tree edges first
    std::vector<int> up(n), size(n, 1);
    std::iota(up.begin(), up.end(), 0);
    long long total = 0;
    for (auto [w, v] : order) {
        int a = find(up, v), b = find(up, tree.parent[v]);
        total += w * size[a] * size[b];  // pairs whose weakest edge is this one
        up[a] = b;
        size[b] += size[a];
    }
    return total;
}
// [endregion]

int main() {
    Input in = read_network();
    std::cout << sum_over_pairs(gomory_hu(in.n, in.edges)) << '\n';
}
