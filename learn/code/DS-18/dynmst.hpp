#pragma once
#include <algorithm>
#include <numeric>
#include <vector>

// [region types]
struct Edge { int u, v, id; };            // endpoints in the current small graph, vertices 0..n-1
struct Change { int id, weight; };        // at this step, edge id gets this weight

struct Groups {
    std::vector<int> p;
    explicit Groups(int n) : p(n) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) {
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};
// [endregion]
// [region solve]
struct OfflineMst {
    std::vector<int> weight;              // current weight of every edge
    std::vector<Change> changes;
    std::vector<long long> answer;        // forest weight after each change
    std::vector<char> moving;             // scratch marks, one per edge, all 0 between uses

    void solve(int l, int r, int n, std::vector<Edge> edges, long long base) {
        auto cheaper = [&](const Edge& x, const Edge& y) { return weight[x.id] < weight[y.id]; };
        if (l == r) {
            weight[changes[l].id] = changes[l].weight;
            std::sort(edges.begin(), edges.end(), cheaper);
            Groups g(n);
            for (const Edge& e : edges)
                if (g.unite(e.u, e.v)) base += weight[e.id];
            answer[l] = base;
            return;
        }
        moving.resize(weight.size(), 0);
        for (int i = l; i <= r; ++i) moving[changes[i].id] = 1;
        std::vector<Edge> live, still;
        for (const Edge& e : edges) (moving[e.id] ? live : still).push_back(e);
        for (int i = l; i <= r; ++i) moving[changes[i].id] = 0;
        std::sort(still.begin(), still.end(), cheaper);

        // Contract: still edges that are needed even if every moving edge were free.
        Groups trial(n), sure(n);
        for (const Edge& e : live) trial.unite(e.u, e.v);
        for (const Edge& e : still)
            if (trial.unite(e.u, e.v)) {
                sure.unite(e.u, e.v);
                base += weight[e.id];
            }
        // Reduce: drop still edges that lose even if every moving edge were missing.
        std::vector<Edge> kept;
        Groups alone(n);
        for (const Edge& e : still) {
            int a = sure.find(e.u), b = sure.find(e.v);
            if (alone.unite(a, b)) kept.push_back(e);
        }
        kept.insert(kept.end(), live.begin(), live.end());

        std::vector<int> label(n, -1);    // renumber only the vertices still touched
        int count = 0;
        auto rename = [&](int v) {
            v = sure.find(v);
            if (label[v] < 0) label[v] = count++;
            return label[v];
        };
        for (Edge& e : kept) e = {rename(e.u), rename(e.v), e.id};
        int mid = (l + r) / 2;
        solve(l, mid, count, kept, base);
        solve(mid + 1, r, count, kept, base);
    }
};
// [endregion]
