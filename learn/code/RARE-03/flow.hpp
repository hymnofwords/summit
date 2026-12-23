#pragma once
#include <algorithm>
#include <climits>
#include <vector>

struct Edge { int u, v; long long w; };

// [region flow]
struct Flow {
    struct Arc { int to; long long cap, left; };
    std::vector<Arc> arcs;
    std::vector<std::vector<int>> out;
    std::vector<int> level, next;

    explicit Flow(int n) : out(n), level(n), next(n) {}

    // An undirected pipe: each direction can carry w, and each is the other's reverse.
    void add(int u, int v, long long w) {
        out[u].push_back((int)arcs.size());
        arcs.push_back({v, w, w});
        out[v].push_back((int)arcs.size());
        arcs.push_back({u, w, w});
    }

    bool layers(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        std::vector<int> queue{s};
        level[s] = 0;
        for (std::size_t i = 0; i < queue.size(); ++i)
            for (int id : out[queue[i]])
                if (arcs[id].left > 0 && level[arcs[id].to] < 0) {
                    level[arcs[id].to] = level[queue[i]] + 1;
                    queue.push_back(arcs[id].to);
                }
        return level[t] >= 0;
    }

    long long push(int u, int t, long long want) {
        if (u == t) return want;
        for (int& i = next[u]; i < (int)out[u].size(); ++i) {
            int id = out[u][i];
            Arc& a = arcs[id];
            if (a.left == 0 || level[a.to] != level[u] + 1) continue;
            long long got = push(a.to, t, std::min(want, a.left));
            if (got == 0) continue;
            a.left -= got;
            arcs[id ^ 1].left += got;
            return got;
        }
        return 0;
    }

    // Maximum s-t flow. Afterwards level[v] >= 0 marks the source side of a minimum cut.
    long long run(int s, int t) {
        for (Arc& a : arcs) a.left = a.cap;
        long long total = 0;
        while (layers(s, t)) {
            std::fill(next.begin(), next.end(), 0);
            while (long long got = push(s, t, LLONG_MAX)) total += got;
        }
        return total;
    }
};
// [endregion]
