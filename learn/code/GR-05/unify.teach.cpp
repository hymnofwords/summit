// Make the cheapest network unique, teaching version: count, inside every cost class, the candidates that were not taken.
// Input: n m, then m roads a b w; the graph is connected.
// Output: the fewest roads whose cost must be raised by 1 so that the cheapest network keeps its total cost and becomes unique.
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
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        parent[a] = b;
        return true;
    }
};

int raisesNeeded(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    DSU dsu(n);
    int raises = 0;
    size_t i = 0;
    while (i < roads.size()) {
        size_t j = i;
        while (j < roads.size() && roads[j].w == roads[i].w) ++j;
        int candidates = 0, taken = 0;
        for (size_t k = i; k < j; ++k)
            if (dsu.find(roads[k].a) != dsu.find(roads[k].b)) ++candidates;
        for (size_t k = i; k < j; ++k) taken += dsu.unite(roads[k].a, roads[k].b);
        raises += candidates - taken;                       // each left-out candidate is a rival that must become dearer
        i = j;
    }
    return raises;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::cout << raisesNeeded(n, roads) << "\n";
}
