// Islands with free bridges, teaching version: Kruskal after the free bridges are already in place.
// Input: n m k, then k pairs a b (towns already joined for free), then m ferry links a b w.
// Output: "count cost" (how many ferry links to build and their total cost), or -1 if the towns cannot all be joined.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct Ferry { int a, b; long long w; };

struct DSU {
    std::vector<int> parent;
    int groups;
    explicit DSU(int n) : parent(n + 1), groups(n) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        parent[a] = b;
        --groups;
        return true;
    }
};

// Returns {count, cost}, or {-1, 0} when the towns stay in more than one group.
std::pair<int, long long> finishNetwork(int n, const std::vector<std::pair<int, int>>& free, std::vector<Ferry> ferries) {
    DSU dsu(n);
    for (auto [a, b] : free) dsu.unite(a, b);               // the free bridges are joined first, at no cost
    std::sort(ferries.begin(), ferries.end(), [](const Ferry& x, const Ferry& y) { return x.w < y.w; });
    int count = 0;
    long long cost = 0;
    for (const Ferry& f : ferries)
        if (dsu.unite(f.a, f.b)) ++count, cost += f.w;
    if (dsu.groups > 1) return {-1, 0};
    return {count, cost};
}
// [endregion]

int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::pair<int, int>> free(k);
    for (auto& [a, b] : free) std::cin >> a >> b;
    std::vector<Ferry> ferries(m);
    for (Ferry& f : ferries) std::cin >> f.a >> f.b >> f.w;
    auto [count, cost] = finishNetwork(n, free, ferries);
    if (count < 0) std::cout << "-1\n";
    else std::cout << count << " " << cost << "\n";
}
