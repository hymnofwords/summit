// Runner-up network, teaching version: one swap away from the cheapest network.
// Input: n m, then m roads a b w; the graph is connected and n <= 1000.
// Output: the second smallest total cost among all spanning trees (equal totals count separately), or -1 if only one spanning tree exists.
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

long long runnerUp(int n, std::vector<Road> roads) {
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
    // heaviest[s][v] = the dearest road on the tree path from s to v, found by one walk from every start s
    std::vector<std::vector<long long>> heaviest(n + 1, std::vector<long long>(n + 1, 0));
    for (int s = 1; s <= n; ++s) {
        std::vector<std::pair<int, int>> stack = {{s, 0}};   // (town, parent)
        while (!stack.empty()) {
            auto [v, par] = stack.back();
            stack.pop_back();
            for (auto [u, w] : tree[v])
                if (u != par) {
                    heaviest[s][u] = std::max(heaviest[s][v], w);
                    stack.push_back({u, v});
                }
        }
    }
    long long best = -1;
    for (const Road& r : roads) {
        if (r.inTree || r.a == r.b) continue;
        long long candidate = total + r.w - heaviest[r.a][r.b];   // add this road, drop the dearest road of the cycle it closes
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
    std::cout << runnerUp(n, roads) << "\n";
}
