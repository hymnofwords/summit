#pragma once
#include <algorithm>
#include <utility>
#include <vector>
#include "chain.hpp"

// A fixed tree with one booth per vertex (0-based). Sends x along the path u -> v.
struct TreeBooths {
    std::vector<int> parent, depth, head, pos;
    Chain up, down;                                  // up: high position to low position
    int n;

    TreeBooths(const std::vector<std::vector<int>>& adj, const std::vector<Fn>& booth)
        : parent(adj.size(), -1), depth(adj.size(), 0), head(adj.size()), pos(adj.size()),
          up(std::vector<Fn>(adj.size())), down(std::vector<Fn>(adj.size())), n(int(adj.size())) {
        // Parents and subtree sizes without recursion.
        std::vector<int> order{0}, size(adj.size(), 1), heavy(adj.size(), -1);
        for (std::size_t i = 0; i < order.size(); ++i) {
            const int x = order[i];
            for (int y : adj[x])
                if (y != parent[x]) { parent[y] = x; depth[y] = depth[x] + 1; order.push_back(y); }
        }
        for (int i = n - 1; i > 0; --i) {
            const int x = order[i], p = parent[x];
            size[p] += size[x];
            if (heavy[p] < 0 || size[heavy[p]] < size[x]) heavy[p] = x;
        }
        int next = 0;
        for (int x : order) {
            if (parent[x] >= 0 && heavy[parent[x]] == x) continue;       // not the top of a chain
            for (int y = x; y >= 0; y = heavy[y]) { head[y] = x; pos[y] = next++; }
        }
        for (int x = 0; x < n; ++x) set(x, booth[std::size_t(x)]);
    }

    void set(int x, const Fn& f) {
        down.set(pos[x], f);
        up.set(n - 1 - pos[x], f);                   // the same booths, stored mirrored
    }

    // [region path]
    Fn path(int u, int v) const {
        Fn from_u, to_v;                             // to_v is built from its end backwards
        while (head[u] != head[v]) {
            if (depth[head[u]] >= depth[head[v]]) {  // climb on u's side: travel upwards
                from_u = then(from_u, up.get(n - 1 - pos[u], n - 1 - pos[head[u]]));
                u = parent[head[u]];
            } else {                                 // climb on v's side: travel downwards
                to_v = then(down.get(pos[head[v]], pos[v]), to_v);
                v = parent[head[v]];
            }
        }
        const Fn last = pos[u] >= pos[v] ? up.get(n - 1 - pos[u], n - 1 - pos[v]) : down.get(pos[u], pos[v]);
        return then(then(from_u, last), to_v);
    }
    // [endregion]
};
