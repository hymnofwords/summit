#pragma once
#include <algorithm>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

// [region contract]
using Edges = std::vector<std::pair<int, int>>;
struct Clubs {
    std::vector<int> boss;
    explicit Clubs(int n) : boss(n) { std::iota(boss.begin(), boss.end(), 0); }
    int find(int v) { while (boss[v] != v) v = boss[v] = boss[boss[v]]; return v; }
};
// One run: contract edges in random order until two groups remain; count the edges between them.
inline int contract_once(int n, Edges edges, std::mt19937& rng) {
    std::shuffle(edges.begin(), edges.end(), rng);
    Clubs clubs(n);
    int groups = n;
    for (auto [u, v] : edges) {
        if (groups == 2) break;
        int a = clubs.find(u), b = clubs.find(v);
        if (a != b) { clubs.boss[a] = b; --groups; }
    }
    int across = 0;
    for (auto [u, v] : edges) across += clubs.find(u) != clubs.find(v);
    return across;
}
// [endregion]

// [region repeat]
// Connected graph, n >= 2. A wrong (too large) answer has probability at most about e^-factor.
inline int min_cut(int n, const Edges& edges, int factor, std::mt19937& rng) {
    int best = static_cast<int>(edges.size());
    long long runs = static_cast<long long>(factor) * n * (n - 1) / 2;
    while (runs--) best = std::min(best, contract_once(n, edges, rng));
    return best;
}
// [endregion]
