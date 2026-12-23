// Narrowest bridge, teaching version: add the widest roads first until towns 1 and n meet.
// Input: n m, then m two-way roads u v c (capacity c). Output: the largest value x such that some route
// from town 1 to town n uses only roads of capacity at least x, or -1 if no route exists. n >= 2.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct DSU {
    std::vector<int> parent;
    explicit DSU(int n) : parent(n + 1) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    void unite(int a, int b) { parent[find(a)] = find(b); }
};

struct Road { int u, v; long long cap; };

long long widestRoute(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& a, const Road& b) { return a.cap > b.cap; });
    DSU dsu(n);
    for (const Road& r : roads) {                           // widest first: the first road that joins 1 and n is the answer
        dsu.unite(r.u, r.v);
        if (dsu.find(1) == dsu.find(n)) return r.cap;
    }
    return -1;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.u >> r.v >> r.cap;
    std::cout << widestRoute(n, roads) << "\n";
}
