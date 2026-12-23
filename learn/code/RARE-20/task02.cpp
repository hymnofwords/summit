// Task 02: count proper 3-colourings, given a tree decomposition of small width.
#include <iostream>
#include <utility>
#include <vector>
#include "graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const long long MOD = 1000000007;
    int n = 0, m = 0, k = 0;
    std::cin >> n >> m >> k;
    Graph g = read_edges(n, m);
    std::vector<std::vector<int>> bag(k), tree(k);
    for (auto& b : bag) {
        int size = 0;
        std::cin >> size;
        b.resize(size);
        for (int& v : b) std::cin >> v, --v;
    }
    for (int e = 1; e < k; ++e) {
        int i = 0, j = 0;
        std::cin >> i >> j;
        tree[i - 1].push_back(j - 1);
        tree[j - 1].push_back(i - 1);
    }
    // A list in which every bag comes after its parent.
    std::vector<int> order{0}, parent(k, -1);
    for (int t = 0; t < int(order.size()); ++t)
        for (int y : tree[order[t]])
            if (y != parent[order[t]]) parent[y] = order[t], order.push_back(y);

    std::vector<int> power{1};
    for (int i = 0; i < 12; ++i) power.push_back(power.back() * 3);
    auto digit = [&](int code, int a) { return code / power[a] % 3; };
    std::vector<std::vector<long long>> ways(k);
    for (int i = 0; i < k; ++i) {
        const auto& b = bag[i];
        std::vector<std::pair<int, int>> inside;
        for (int x = 0; x < int(b.size()); ++x)
            for (int y = x + 1; y < int(b.size()); ++y)
                if (g.joined(b[x], b[y])) inside.push_back({x, y});
        ways[i].assign(power[b.size()], 1);
        for (int code = 0; code < power[b.size()]; ++code)
            for (auto [x, y] : inside)
                if (digit(code, x) == digit(code, y)) ways[i][code] = 0;
    }
    for (int t = k - 1; t > 0; --t) {
        int i = order[t], p = parent[i];
        std::vector<std::pair<int, int>> same;  // (position in child, position in parent)
        for (int a = 0; a < int(bag[i].size()); ++a)
            for (int b = 0; b < int(bag[p].size()); ++b)
                if (bag[i][a] == bag[p][b]) same.push_back({a, b});
        std::vector<long long> pile(power[same.size()], 0);
        for (int code = 0; code < int(ways[i].size()); ++code) {
            int key = 0;
            for (int s = 0; s < int(same.size()); ++s) key += digit(code, same[s].first) * power[s];
            pile[key] = (pile[key] + ways[i][code]) % MOD;
        }
        // A child vertex that the parent lacks has now been summed over, exactly once.
        for (int code = 0; code < int(ways[p].size()); ++code) {
            int key = 0;
            for (int s = 0; s < int(same.size()); ++s) key += digit(code, same[s].second) * power[s];
            ways[p][code] = ways[p][code] * pile[key] % MOD;
        }
    }
    long long total = 0;
    for (long long x : ways[0]) total = (total + x) % MOD;
    std::cout << total << '\n';
}
