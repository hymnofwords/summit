// The same family as gen.cpp, without the weights line.
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
#include <utility>

int main(int, char** argv) {
    std::mt19937 rng(unsigned(std::atoi(argv[1])));
    auto pick = [&](int lo, int hi) { return lo + int(rng() % unsigned(hi - lo + 1)); };
    int n = pick(1, 10), percent = pick(5, 45);
    std::set<std::pair<int, int>> edges;
    for (int u = 1; u <= n; ++u)
        for (int v = u + 1; v <= n; ++v)
            if (pick(1, 100) <= percent) edges.insert({u, v});
    std::cout << n << ' ' << edges.size() << '\n';
    for (auto [u, v] : edges) std::cout << u << ' ' << v << '\n';
}
