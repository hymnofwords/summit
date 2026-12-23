// Candidate decompositions: a good one (from input order), then perhaps damaged.
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>
#include "decomp.hpp"

int main(int, char** argv) {
    std::mt19937 rng(unsigned(std::atoi(argv[1])));
    auto pick = [&](int lo, int hi) { return lo + int(rng() % unsigned(hi - lo + 1)); };
    int n = pick(1, 8);
    Graph g(n);
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v)
            if (pick(0, 2) == 0) g.add(u, v);
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    Decomposition d = from_order(g, order);
    std::vector<std::pair<int, int>> links;
    for (int i = 0; i < n; ++i)
        if (d.parent[i] >= 0) links.push_back({i, d.parent[i]});
    for (int damage = pick(0, 3); damage > 0; --damage) {
        int i = pick(0, n - 1), kind = pick(0, 3);
        if (kind == 0 && !d.bag[i].empty()) d.bag[i].erase(d.bag[i].begin() + pick(0, int(d.bag[i].size()) - 1));
        if (kind == 1) {
            int v = pick(0, n - 1);
            bool there = false;
            for (int x : d.bag[i]) there = there || x == v;
            if (!there) d.bag[i].push_back(v);
        }
        if (kind == 2 && !links.empty()) links.erase(links.begin() + pick(0, int(links.size()) - 1));
        if (kind == 3 && n > 1) {
            int u = pick(0, n - 1);
            g.add(u, (u + pick(1, n - 1)) % n);  // an edge the bags may not cover
        }
    }
    int m = 0;
    for (int u = 0; u < n; ++u)
        for (int v : g.next[u]) m += u < v;
    std::cout << n << ' ' << m << ' ' << d.bag.size() << '\n';
    for (int u = 0; u < n; ++u)
        for (int v : g.next[u])
            if (u < v) std::cout << u + 1 << ' ' << v + 1 << '\n';
    for (const auto& b : d.bag) {
        std::cout << b.size();
        for (int v : b) std::cout << ' ' << v + 1;
        std::cout << '\n';
    }
    for (auto [i, j] : links) std::cout << i + 1 << ' ' << j + 1 << '\n';
}
