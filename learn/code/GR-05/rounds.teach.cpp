// Borůvka by the book, teaching version: every group takes its cheapest outgoing road in each round.
// Input: n m, then m roads a b w. Ties between equal costs go to the road that appears earlier in the input.
// Output: "rounds cost" (how many rounds Borůvka needs and the total cost of the network it builds), or -1 if the towns cannot all be joined.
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

// Returns {rounds, cost}, or {-1, 0} when some town can never be reached.
std::pair<int, long long> boruvka(int n, const std::vector<Road>& roads) {
    DSU dsu(n);
    int groups = n, rounds = 0, m = roads.size();
    long long cost = 0;
    while (groups > 1) {
        std::vector<int> cheapest(n + 1, -1);               // cheapest[g] = index of the best road leaving group g
        for (int i = 0; i < m; ++i) {
            int ga = dsu.find(roads[i].a), gb = dsu.find(roads[i].b);
            if (ga == gb) continue;                         // inside one group: not an exit
            for (int g : {ga, gb})
                if (cheapest[g] < 0 || roads[i].w < roads[cheapest[g]].w) cheapest[g] = i;   // equal cost keeps the earlier road
        }
        bool merged = false;
        for (int g = 1; g <= n; ++g) {
            if (cheapest[g] < 0) continue;
            const Road& r = roads[cheapest[g]];
            if (dsu.unite(r.a, r.b)) {                      // the same road is often chosen by both of its groups
                --groups;
                cost += r.w;
                merged = true;
            }
        }
        if (!merged) return {-1, 0};                        // no group has an exit: the graph is not connected
        ++rounds;
    }
    return {rounds, cost};
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    auto [rounds, cost] = boruvka(n, roads);
    if (rounds < 0) std::cout << "-1\n";
    else std::cout << rounds << " " << cost << "\n";
}
