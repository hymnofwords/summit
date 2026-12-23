// Largest spacing, teaching version: Kruskal stopped when k groups remain, then the next useful road is the spacing.
// Input: n m k, then m roads a b w; the graph is connected and 1 <= k <= n.
// Output: split the towns into exactly k non-empty groups so that the cheapest road between two different groups is as dear
// as possible; print that cost, or -1 when k = 1 (then no road leaves a group).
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

long long largestSpacing(int n, int k, std::vector<Road> roads) {
    if (k == 1) return -1;
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    DSU dsu(n);
    int groups = n;
    for (const Road& r : roads) {
        if (dsu.find(r.a) == dsu.find(r.b)) continue;       // inside a group: it does not matter
        if (groups == k) return r.w;                        // the first road that would merge two of the k groups
        dsu.unite(r.a, r.b);
        --groups;
    }
    return -1;                                              // not reached for a connected graph and k >= 2
}
// [endregion]

int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::cout << largestSpacing(n, k, roads) << "\n";
}
