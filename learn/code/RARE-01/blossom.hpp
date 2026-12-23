#pragma once
#include <algorithm>
#include <numeric>
#include <vector>
#ifndef ON_GROW
#define ON_GROW(u, w)
#define ON_SHRINK(u, w, b)
#define ON_PATH(w)
#endif
using Graph = std::vector<std::vector<int>>;

// [region state]
struct Blossom {
    const Graph& g;
    int n;
    std::vector<int> mate;    // partner in the matching, -1 if free
    std::vector<int> parent;  // the unmatched step back towards the root
    std::vector<int> base;    // base of the blossom that holds each vertex
    std::vector<int> outer;   // 1: even distance from the root
    std::vector<int> queue;   // outer vertices waiting to be scanned

    explicit Blossom(const Graph& graph)
        : g(graph), n((int)graph.size()), mate(n, -1), parent(n), base(n), outer(n) {}
// [endregion]

// [region shrink]
    int common_base(int a, int b) const {
        std::vector<int> seen(n, 0);
        for (;;) {  // climb from a to the root, one base at a time
            a = base[a];
            seen[a] = 1;
            if (mate[a] == -1) break;
            a = parent[mate[a]];
        }
        for (;;) {  // climb from b until the paths meet
            b = base[b];
            if (seen[b]) return b;
            b = parent[mate[b]];
        }
    }

    void walk_side(int v, int b, int child, std::vector<int>& inside) {
        while (base[v] != b) {
            inside[base[v]] = inside[base[mate[v]]] = 1;
            parent[v] = child;  // lets a path go the other way round
            child = mate[v];
            v = parent[mate[v]];
        }
    }

    void shrink(int u, int w) {
        int b = common_base(u, w);
        ON_SHRINK(u, w, b);
        std::vector<int> inside(n, 0);
        walk_side(u, b, w, inside);
        walk_side(w, b, u, inside);
        for (int x = 0; x < n; ++x) {
            if (!inside[base[x]]) continue;
            base[x] = b;
            if (!outer[x]) {  // an old inner vertex becomes outer
                outer[x] = 1;
                queue.push_back(x);
            }
        }
    }
// [endregion]

// [region search]
    // Returns the free far end of an augmenting path from root, or -1.
    int search(int root) {
        std::fill(parent.begin(), parent.end(), -1);
        std::fill(outer.begin(), outer.end(), 0);
        std::iota(base.begin(), base.end(), 0);
        outer[root] = 1;
        queue.assign(1, root);
        for (std::size_t head = 0; head < queue.size(); ++head) {
            int u = queue[head];
            for (int w : g[u]) {
                if (base[u] == base[w]) continue;  // inside one blossom
                if (outer[w]) {
                    shrink(u, w);  // outer to outer: an odd cycle
                } else if (parent[w] == -1) {
                    parent[w] = u;  // w becomes inner
                    if (mate[w] == -1) {
                        ON_PATH(w);
                        return w;
                    }
                    ON_GROW(u, w);
                    outer[mate[w]] = 1;
                    queue.push_back(mate[w]);
                }
            }
        }
        return -1;
    }
// [endregion]

// [region solve]
    void augment(int w) {
        while (w != -1) {
            int u = parent[w];
            int next = mate[u];
            mate[w] = u;
            mate[u] = w;
            w = next;
        }
    }

    int solve() {
        int size = 0;
        for (int root = 0; root < n; ++root) {
            if (mate[root] != -1) continue;
            int end = search(root);
            if (end != -1) {
                augment(end);
                ++size;
            }
        }
        return size;
    }
};
// [endregion]
