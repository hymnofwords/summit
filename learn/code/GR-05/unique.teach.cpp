// Is the cheapest network unique? Teaching version: Kruskal that looks at one cost class at a time.
// Input: n m, then m roads a b w; the graph is connected. Output: YES if exactly one cheapest network exists, else NO.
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

bool cheapestNetworkIsUnique(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    DSU dsu(n);
    size_t i = 0;
    while (i < roads.size()) {
        size_t j = i;
        while (j < roads.size() && roads[j].w == roads[i].w) ++j;       // roads[i..j) all cost the same
        int candidates = 0, taken = 0;
        for (size_t k = i; k < j; ++k)                      // before touching the groups: which roads of this cost could join two groups?
            if (dsu.find(roads[k].a) != dsu.find(roads[k].b)) ++candidates;
        for (size_t k = i; k < j; ++k)
            if (dsu.unite(roads[k].a, roads[k].b)) ++taken;
        if (candidates != taken) return false;              // some candidate was left out although it was just as cheap
        i = j;
    }
    return true;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::cout << (cheapestNetworkIsUnique(n, roads) ? "YES" : "NO") << "\n";
}
