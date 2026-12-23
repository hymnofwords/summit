// A small graph together with a tree decomposition of it, bags numbered at random.
#include <algorithm>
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
    int n = pick(1, 8), percent = pick(0, 60);
    Graph g(n);
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v)
            if (pick(1, 100) <= percent) g.add(u, v);
    Decomposition d = from_order(g, min_degree_order(g));
    std::vector<std::pair<int, int>> links;
    int last_root = -1, m = 0;
    for (int i = 0; i < n; ++i) {
        if (d.parent[i] >= 0) links.push_back({i, d.parent[i]});
        else {
            if (last_root >= 0) links.push_back({last_root, i});  // roots share nothing
            last_root = i;
        }
    }
    std::vector<int> name(n);
    std::iota(name.begin(), name.end(), 0);
    std::shuffle(name.begin(), name.end(), rng);
    std::vector<std::vector<int>> bag(n);
    for (int i = 0; i < n; ++i) bag[name[i]] = d.bag[i];
    for (int u = 0; u < n; ++u) m += int(g.next[u].size());
    std::cout << n << ' ' << m / 2 << ' ' << n << '\n';
    for (int u = 0; u < n; ++u)
        for (int v : g.next[u])
            if (u < v) std::cout << u + 1 << ' ' << v + 1 << '\n';
    for (const auto& b : bag) {
        std::cout << b.size();
        for (int v : b) std::cout << ' ' << v + 1;
        std::cout << '\n';
    }
    for (auto [i, j] : links) std::cout << name[i] + 1 << ' ' << name[j] + 1 << '\n';
}
