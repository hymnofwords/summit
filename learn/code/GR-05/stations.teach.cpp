// Power stations, teaching version: Kruskal with one extra "ground" town.
// Input: n m, then n station prices c_1..c_n, then m cables a b w (cable of cost w between villages a and b).
// Output: the least total cost so that every village is connected through cables to some village that has a station.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
struct Link { int a, b; long long w; };

struct DSU {
    std::vector<int> parent;
    explicit DSU(int n) : parent(n) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        parent[a] = b;
        return true;
    }
};

long long cheapestPower(int n, const std::vector<long long>& station, std::vector<Link> links) {
    for (int v = 1; v <= n; ++v) links.push_back({0, v, station[v]});   // a station = a link to the ground town 0
    std::sort(links.begin(), links.end(), [](const Link& x, const Link& y) { return x.w < y.w; });
    DSU dsu(n + 1);
    long long total = 0;
    for (const Link& e : links)
        if (dsu.unite(e.a, e.b)) total += e.w;              // Kruskal: keep a link that joins two different groups
    return total;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<long long> station(n + 1);
    for (int v = 1; v <= n; ++v) std::cin >> station[v];
    std::vector<Link> links(m);
    for (Link& e : links) std::cin >> e.a >> e.b >> e.w;
    std::cout << cheapestPower(n, station, links) << "\n";
}
