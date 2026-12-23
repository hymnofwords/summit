// Spread of the spanning trees, teaching version: one Kruskal ascending, one descending.
// Input: n m, then m roads a b w; the graph is connected.
// Output: (total of the most expensive spanning tree) - (total of the cheapest spanning tree).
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

long long treeTotal(int n, const std::vector<Road>& sorted) {   // Kruskal over roads that are already in the order wanted
    DSU dsu(n);
    long long total = 0;
    for (const Road& r : sorted)
        if (dsu.unite(r.a, r.b)) total += r.w;
    return total;
}

long long spread(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    long long cheapest = treeTotal(n, roads);
    std::reverse(roads.begin(), roads.end());
    long long dearest = treeTotal(n, roads);
    return dearest - cheapest;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::cout << spread(n, roads) << "\n";
}
