#pragma once
#include <algorithm>
#include <vector>

// A simple graph on n vertices with more than (k-1)*n edges, k >= 2,
// always has a cycle through at least k+1 vertices. Find one.
// [region core]
// Remove vertices with fewer than k neighbours until none is left to remove.
std::vector<char> core(const std::vector<std::vector<int>>& g, int k) {
    int n = static_cast<int>(g.size());
    std::vector<int> degree(n), queue;
    std::vector<char> alive(n, 1);
    for (int v = 0; v < n; ++v) {
        degree[v] = static_cast<int>(g[v].size());
        if (degree[v] < k) { alive[v] = 0; queue.push_back(v); }
    }
    for (std::size_t i = 0; i < queue.size(); ++i)
        for (int to : g[queue[i]])
            if (alive[to] && --degree[to] < k) { alive[to] = 0; queue.push_back(to); }
    return alive;
}
// [endregion]

// [region walk]
// Walk to unvisited survivors until stuck. The last vertex then has all its surviving
// neighbours on the path; close the cycle with the one that lies earliest.
std::vector<int> long_cycle(const std::vector<std::vector<int>>& g, int k) {
    int n = static_cast<int>(g.size());
    std::vector<char> alive = core(g, k);
    std::vector<int> place(n, -1), path;
    int v = 0;
    while (v < n && !alive[v]) ++v;
    if (v == n) return {};
    std::vector<std::size_t> next(n, 0);
    while (true) {
        place[v] = static_cast<int>(path.size());
        path.push_back(v);
        std::size_t& i = next[v];
        while (i < g[v].size() && (!alive[g[v][i]] || place[g[v][i]] >= 0)) ++i;
        if (i == g[v].size()) break;
        v = g[v][i];
    }
    int first = place[v];
    for (int to : g[v])
        if (alive[to]) first = std::min(first, place[to]);
    return {path.begin() + first, path.end()};
}
// [endregion]
