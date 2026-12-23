// Groups at a threshold, teaching version: the cost of every merge that Kruskal makes, in order.
// Input: n m q, then m roads a b w, then q limits T (the graph may be disconnected).
// Output: for each limit T, the number of connected groups of towns when only roads of cost at most T exist, on one line.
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

std::vector<long long> mergeCosts(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    DSU dsu(n);
    std::vector<long long> costs;                           // already in ascending order
    for (const Road& r : roads)
        if (dsu.unite(r.a, r.b)) costs.push_back(r.w);
    return costs;
}

int groupsAt(int n, const std::vector<long long>& costs, long long limit) {
    int merges = std::upper_bound(costs.begin(), costs.end(), limit) - costs.begin();   // merges with cost <= limit
    return n - merges;
}
// [endregion]

int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::vector<long long> costs = mergeCosts(n, roads);
    for (int i = 0; i < q; ++i) {
        long long limit;
        std::cin >> limit;
        std::cout << groupsAt(n, costs, limit) << (i + 1 < q ? ' ' : '\n');
    }
    if (q == 0) std::cout << "\n";
}
