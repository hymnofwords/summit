#pragma once
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

// [region tour]
// Each vertex is written twice: once on the way in (tin) and once on the way out (tout).
struct Tour {
    std::vector<int> tin, tout, order, depth;
    std::vector<std::vector<int>> up;              // up[k][v] = the 2^k-th ancestor of v
    Tour(int n, const std::vector<std::vector<int>>& adj)
        : tin(n), tout(n), order(2 * n), depth(n, 0), up(1, std::vector<int>(n, 0)) {
        std::vector<int> next(n, 0), stack{0};
        int time = 0;
        order[0] = 0;
        tin[0] = time++;
        while (!stack.empty()) {                   // no recursion: a path of 10^5 vertices is safe
            int u = stack.back();
            if (next[u] < static_cast<int>(adj[u].size())) {
                int v = adj[u][next[u]++];
                if (v == up[0][u] && u != 0) continue;
                up[0][v] = u;
                depth[v] = depth[u] + 1;
                order[time] = v;
                tin[v] = time++;
                stack.push_back(v);
            } else {
                order[time] = u;
                tout[u] = time++;
                stack.pop_back();
            }
        }
        for (int k = 1; (1 << k) < n; ++k) {
            up.push_back(std::vector<int>(n));
            for (int v = 0; v < n; ++v) up[k][v] = up[k - 1][up[k - 1][v]];
        }
    }
    int lca(int u, int v) const {
        if (depth[u] < depth[v]) std::swap(u, v);
        for (int k = 0, gap = depth[u] - depth[v]; gap > 0; ++k, gap /= 2)
            if (gap % 2) u = up[k][u];
        if (u == v) return u;
        for (int k = static_cast<int>(up.size()) - 1; k >= 0; --k)
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        return up[0][u];
    }
};
// [endregion]

// [region range]
struct PathRange { int l, r, extra; };             // extra = vertex to add by hand, or -1
inline PathRange path_range(const Tour& t, int u, int v) {
    if (t.tin[u] > t.tin[v]) std::swap(u, v);
    int w = t.lca(u, v);
    if (w == u) return {t.tin[u], t.tin[v], -1};   // v lies below u
    return {t.tout[u], t.tin[v], w};               // leave u, walk over to v
}
// [endregion]

// [region solve]
struct PathAnswer { int distinct, lonely; };       // colours on the path; colours seen exactly once

// Colours are in [0, n). One answer per (u, v) pair.
inline std::vector<PathAnswer> path_colours(int n, const std::vector<std::vector<int>>& adj,
                                            const std::vector<int>& colour,
                                            const std::vector<std::pair<int, int>>& asks) {
    Tour tour(n, adj);
    int q = static_cast<int>(asks.size());
    int block = std::max(1, static_cast<int>(2 * n / std::sqrt(q + 1.0)));
    std::vector<PathRange> range;
    for (auto [u, v] : asks) range.push_back(path_range(tour, u, v));
    std::vector<int> ids(q);
    for (int i = 0; i < q; ++i) ids[i] = i;
    std::sort(ids.begin(), ids.end(), [&](int x, int y) {
        int bx = range[x].l / block, by = range[y].l / block;
        if (bx != by) return bx < by;
        return bx % 2 ? range[x].r > range[y].r : range[x].r < range[y].r;
    });
    std::vector<int> count(n, 0);
    std::vector<char> inside(n, 0);
    int distinct = 0, lonely = 0;
    auto toggle = [&](int v) {                     // the same move adds and removes
        int& c = count[colour[v]];
        lonely -= c == 1;
        distinct -= c > 0;
        c += inside[v] ? -1 : 1;
        inside[v] = !inside[v];
        lonely += c == 1;
        distinct += c > 0;
    };
    std::vector<PathAnswer> answer(q);
    int l = 0, r = -1;
    for (int i : ids) {
        auto [ql, qr, extra] = range[i];
        while (l > ql) toggle(tour.order[--l]);
        while (r < qr) toggle(tour.order[++r]);
        while (l < ql) toggle(tour.order[l++]);
        while (r > qr) toggle(tour.order[r--]);
        if (extra >= 0) toggle(extra);
        answer[i] = {distinct, lonely};
        if (extra >= 0) toggle(extra);             // put the window back as it was
    }
    return answer;
}
// [endregion]
