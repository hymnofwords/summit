// Best forest, teaching version: Kruskal in descending order that stops at the first non-positive road.
// Input: n m, then m roads a b w (w may be negative or zero; the graph may be disconnected).
// Output: the largest total weight of a set of roads that contains no cycle (the empty set is allowed).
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

long long bestForest(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w > y.w; });   // heaviest first
    DSU dsu(n);
    long long total = 0;
    for (const Road& r : roads) {
        if (r.w <= 0) break;                                // a road that does not add anything is never worth taking
        if (dsu.unite(r.a, r.b)) total += r.w;
    }
    return total;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::cout << bestForest(n, roads) << "\n";
}
