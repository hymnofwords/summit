// Convoy, teaching version: binary search on the limit, checking with a union-find.
// Input: n m k, then m roads a b w, then k pairs of towns that must each be joined.
// Output: the smallest limit D such that every pair is joined by a route whose roads all cost at most D (0 if no road is needed),
// or -1 if some pair can never be joined.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct Road { int a, b; long long w; };

struct DSU {
    std::vector<int> parent;
    explicit DSU(int n) : parent(n + 1) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    void unite(int a, int b) { parent[find(a)] = find(b); }
};

// Do all pairs meet when only the first `count` roads (the cheapest ones) are used?
bool allJoined(int n, const std::vector<Road>& sorted, int count, const std::vector<std::pair<int, int>>& pairs) {
    DSU dsu(n);
    for (int i = 0; i < count; ++i) dsu.unite(sorted[i].a, sorted[i].b);
    for (auto [x, y] : pairs)
        if (dsu.find(x) != dsu.find(y)) return false;
    return true;
}

long long smallestLimit(int n, std::vector<Road> roads, const std::vector<std::pair<int, int>>& pairs) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    int m = roads.size();
    if (!allJoined(n, roads, m, pairs)) return -1;
    if (allJoined(n, roads, 0, pairs)) return 0;
    int lo = 0, hi = m;                                     // lo roads are not enough, hi roads are enough
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        if (allJoined(n, roads, mid, pairs)) hi = mid;
        else lo = mid;
    }
    return roads[hi - 1].w;                                 // the dearest road among the cheapest hi roads
}
// [endregion]

int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::vector<std::pair<int, int>> pairs(k);
    for (auto& [x, y] : pairs) std::cin >> x >> y;
    std::cout << smallestLimit(n, roads, pairs) << "\n";
}
