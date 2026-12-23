// First cut, teaching version: run time backwards, so removing roads becomes adding roads.
// Input: n m (n >= 2), then m two-way roads u v, then a permutation p[1..m] of 1..m: road p[1] is closed first,
// then p[2], and so on. Output: the smallest k such that after closing roads p[1..k] towns 1 and n are no longer
// connected, or 0 if they were not connected even before anything closed.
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

// Returns the first k after which towns 1 and n are cut apart, or 0 if they never were joined.
int firstCut(int n, const std::vector<std::pair<int, int>>& road, const std::vector<int>& order) {
    int m = (int)road.size();
    DSU dsu(n);
    for (int j = m; j >= 1; --j) {                          // open the roads again, last closed first
        auto [u, v] = road[order[j - 1] - 1];
        dsu.unite(u, v);
        if (dsu.find(1) == dsu.find(n)) return j;           // roads p[j..m] join 1 and n, roads p[j+1..m] do not
    }
    return 0;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> road(m);
    for (auto& r : road) std::cin >> r.first >> r.second;
    std::vector<int> order(m);
    for (int& p : order) std::cin >> p;
    std::cout << firstCut(n, road, order) << "\n";
}
