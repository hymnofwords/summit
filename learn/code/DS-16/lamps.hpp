#pragma once
#include <utility>
#include <vector>

// [region lamps]
// A graph of lamps. toggle(v) switches one lamp; lit_neighbours(v) counts the lit lamps next to v.
struct Lamps {
    int limit;                                     // degree above this = heavy
    std::vector<std::vector<int>> adj, heavy_adj;  // heavy_adj[v] = heavy neighbours of v
    std::vector<int> lit, total;                   // total[h] is kept only for heavy h
    Lamps(int n, const std::vector<std::pair<int, int>>& edges, int threshold)
        : limit(threshold), adj(n), heavy_adj(n), lit(n, 0), total(n, 0) {
        for (auto [u, v] : edges) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        for (int v = 0; v < n; ++v)
            for (int w : adj[v])
                if (heavy(w)) heavy_adj[v].push_back(w);
    }
    bool heavy(int v) const { return static_cast<int>(adj[v].size()) > limit; }
    void toggle(int v) {
        lit[v] ^= 1;
        for (int h : heavy_adj[v]) total[h] += lit[v] ? 1 : -1;      // tell only the hubs
    }
    int lit_neighbours(int v) const {
        if (heavy(v)) return total[v];             // hub: read the board
        int sum = 0;
        for (int w : adj[v]) sum += lit[w];        // small house: go and look
        return sum;
    }
};
// [endregion]
