// Strictly worse network, teaching version: the two largest different weights on every tree path.
// Input: n m, then m roads a b w; the graph is connected and n <= 1000.
// Output: the smallest total cost among spanning trees whose total is strictly larger than the cheapest total, or -1 if none exists.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct Road { int a, b; long long w; bool inTree = false; };

struct DSU {
    std::vector<int> parent;
    explicit DSU(int n) : parent(n + 1) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        parent[a] = b;
        return true;
    }
};

// What a path remembers: its largest weight and the largest weight that is strictly smaller than that (or -1).
struct TopTwo {
    long long first = -1, second = -1;
    TopTwo extend(long long w) const {
        if (w > first) return {w, first};
        if (w == first) return *this;
        return {first, std::max(second, w)};
    }
};

long long strictlyWorse(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    DSU dsu(n);
    long long total = 0;
    std::vector<std::vector<std::pair<int, long long>>> tree(n + 1);
    for (Road& r : roads)
        if (dsu.unite(r.a, r.b)) {
            r.inTree = true;
            total += r.w;
            tree[r.a].push_back({r.b, r.w});
            tree[r.b].push_back({r.a, r.w});
        }
    std::vector<std::vector<TopTwo>> path(n + 1, std::vector<TopTwo>(n + 1));
    for (int s = 1; s <= n; ++s) {
        std::vector<std::pair<int, int>> stack = {{s, 0}};
        while (!stack.empty()) {
            auto [v, par] = stack.back();
            stack.pop_back();
            for (auto [u, w] : tree[v])
                if (u != par) {
                    path[s][u] = path[s][v].extend(w);
                    stack.push_back({u, v});
                }
        }
    }
    long long best = -1;
    for (const Road& r : roads) {
        if (r.inTree || r.a == r.b) continue;
        const TopTwo& t = path[r.a][r.b];
        long long removed = r.w > t.first ? t.first : t.second;   // a tie with the dearest road: remove the next smaller one
        if (removed < 0) continue;                          // nothing smaller on the path: this swap does not change the total
        long long candidate = total + r.w - removed;
        if (best < 0 || candidate < best) best = candidate;
    }
    return best;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::cout << strictlyWorse(n, roads) << "\n";
}
