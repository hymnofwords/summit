#pragma once
#include <algorithm>
#include <numeric>
#include <tuple>
#include <vector>
struct Spanning { long long total; int groups; int joined_at; bool joined; };
// Kruskal from scratch; also notes the weight at which s and t first meet.
inline Spanning spanning(int n, std::vector<std::tuple<int, int, int>> edges, int s, int t) {   // (w, u, v)
    std::sort(edges.begin(), edges.end());
    std::vector<int> p(n + 1);
    std::iota(p.begin(), p.end(), 0);
    auto find = [&](int x) {
        while (p[x] != x) x = p[x];
        return x;
    };
    Spanning r{0, n, 0, s == t};
    for (auto [w, u, v] : edges) {
        int x = find(u), y = find(v);
        if (x == y) continue;
        p[x] = y;
        r.total += w;
        --r.groups;
        if (!r.joined && find(s) == find(t)) { r.joined = true; r.joined_at = w; }
    }
    return r;
}
