// How many cheapest networks? Teaching version: Kruskal one cost class at a time, counting the ways to choose inside each class.
// Input: n m, then m roads a b w; the graph is connected and no cost appears more than 6 times.
// Output: the number of different cheapest networks (sets of n - 1 roads of least total cost), modulo 998244353.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// [region solve]
const long long MOD = 998244353;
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

// Number of ways to pick `need` of the candidate links (given as pairs of group names) that contain no cycle.
int waysToPick(const std::vector<std::pair<int, int>>& cand, int need) {
    int k = cand.size(), ways = 0;
    for (int mask = 0; mask < (1 << k); ++mask) {
        if (__builtin_popcount(mask) != need) continue;
        DSU local(2 * k + 2);                               // group names are mapped to small numbers below
        std::vector<int> names;
        auto id = [&](int g) {
            for (size_t i = 0; i < names.size(); ++i)
                if (names[i] == g) return (int)i;
            names.push_back(g);
            return (int)names.size() - 1;
        };
        bool acyclic = true;
        for (int i = 0; i < k && acyclic; ++i)
            if (mask >> i & 1) acyclic = local.unite(id(cand[i].first), id(cand[i].second));
        if (acyclic) ++ways;
    }
    return ways;
}

long long countCheapestNetworks(int n, std::vector<Road> roads) {
    std::sort(roads.begin(), roads.end(), [](const Road& x, const Road& y) { return x.w < y.w; });
    DSU dsu(n);
    long long answer = 1;
    size_t i = 0;
    while (i < roads.size()) {
        size_t j = i;
        while (j < roads.size() && roads[j].w == roads[i].w) ++j;
        std::vector<std::pair<int, int>> cand;              // links of this cost that join two different groups
        for (size_t k = i; k < j; ++k) {
            int ga = dsu.find(roads[k].a), gb = dsu.find(roads[k].b);
            if (ga != gb) cand.push_back({ga, gb});
        }
        int taken = 0;
        for (size_t k = i; k < j; ++k) taken += dsu.unite(roads[k].a, roads[k].b);   // how many of them any cheapest network uses
        answer = answer * waysToPick(cand, taken) % MOD;
        i = j;
    }
    return answer;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Road> roads(m);
    for (Road& r : roads) std::cin >> r.a >> r.b >> r.w;
    std::cout << countCheapestNetworks(n, roads) << "\n";
}
