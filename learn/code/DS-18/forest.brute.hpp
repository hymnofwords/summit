#pragma once
#include <algorithm>
#include <set>
#include <vector>
// A forest kept as neighbour sets. Every answer comes from a fresh walk.
struct PlainForest {
    std::vector<std::set<int>> adj;
    explicit PlainForest(int n) : adj(n + 1) {}
    bool walk(int u, int target, int from, std::vector<int>& path) const {
        path.push_back(u);
        if (u == target) return true;
        for (int w : adj[u])
            if (w != from && walk(w, target, u, path)) return true;
        path.pop_back();
        return false;
    }
    std::vector<int> path(int u, int v) const {
        std::vector<int> p;
        walk(u, v, 0, p);
        return p;
    }
    void side(int u, int from, std::vector<int>& seen) const {
        seen.push_back(u);
        for (int w : adj[u])
            if (w != from) side(w, u, seen);
    }
    bool link(int u, int v) {
        if (!path(u, v).empty()) return false;
        adj[u].insert(v);
        adj[v].insert(u);
        return true;
    }
    bool cut(int u, int v) {
        if (!adj[u].count(v)) return false;
        adj[u].erase(v);
        adj[v].erase(u);
        return true;
    }
};
