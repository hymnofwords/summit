// A small random weighted graph; some seeds give thin graphs, some dense ones.
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
#include <utility>

int main(int, char** argv) {
    std::mt19937 rng(unsigned(std::atoi(argv[1])));
    auto pick = [&](int lo, int hi) { return lo + int(rng() % unsigned(hi - lo + 1)); };
    int n = pick(1, 10), style = pick(0, 2);
    std::set<std::pair<int, int>> edges;
    if (style == 0) {
        int percent = pick(0, 70);
        for (int u = 1; u <= n; ++u)
            for (int v = u + 1; v <= n; ++v)
                if (pick(1, 100) <= percent) edges.insert({u, v});
    } else {
        // grow along existing edges, then drop some: width at most 2
        for (int v = 2; v <= n; ++v) {
            if (edges.empty() || pick(0, 4) == 0) {
                edges.insert({pick(1, v - 1), v});
            } else {
                auto it = edges.begin();
                std::advance(it, pick(0, int(edges.size()) - 1));
                auto [a, b] = *it;
                edges.insert({a, v});
                edges.insert({b, v});
            }
        }
        for (auto it = edges.begin(); it != edges.end();) it = pick(0, 5) == 0 ? edges.erase(it) : std::next(it);
        if (style == 2 && n >= 2) {
            int u = pick(1, n), v = pick(1, n);
            if (u < v) edges.insert({u, v});
        }
    }
    std::cout << n << ' ' << edges.size() << '\n';
    int top = pick(0, 1) ? 1000000000 : 9;
    for (int v = 0; v < n; ++v) std::cout << pick(0, top) << ' ';
    std::cout << '\n';
    for (auto [u, v] : edges) std::cout << u << ' ' << v << '\n';
}
