#pragma once
#include <bits/stdc++.h>

// Find a hidden vertex of a known tree. ask(v) returns 0 if v is it, else the neighbour of v on the way to it.
// [region centroid]
class CentroidSearch {
    const std::vector<std::vector<int>>& adj_;
    std::vector<char> alive_;                                // vertices that may still be the target
    std::vector<int> size_;
    int measure(int v, int from) {
        size_[v] = 1;
        for (int u : adj_[v])
            if (u != from && alive_[u]) size_[v] += measure(u, v);
        return size_[v];
    }
    int centroid(int v, int from, int total) const {         // walk into any child holding more than half
        for (int u : adj_[v])
            if (u != from && alive_[u] && 2 * size_[u] > total) return centroid(u, v, total);
        return v;
    }
    void keep(int v, int from, std::vector<char>& next) const {
        next[v] = 1;
        for (int u : adj_[v])
            if (u != from && alive_[u]) keep(u, v, next);
    }
public:
    explicit CentroidSearch(const std::vector<std::vector<int>>& adj)
        : adj_(adj), alive_(adj.size(), 1), size_(adj.size(), 0) { alive_[0] = 0; }
    template <class Ask>
    int find(Ask ask) {
        int any = 1;
        while (true) {
            const int total = measure(any, 0);
            const int mid = centroid(any, 0, total);
            if (total == 1) return mid;                      // one candidate left: no question needed
            const int towards = ask(mid);
            if (towards == 0) return mid;
            std::vector<char> next(adj_.size(), 0);
            keep(towards, mid, next);                        // only the branch beyond that edge survives
            alive_.swap(next);
            any = towards;
        }
    }
};
// [endregion]
