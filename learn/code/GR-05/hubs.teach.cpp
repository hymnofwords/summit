// Hubs on a line, teaching version: Borůvka on the complete graph that is never written down.
// Input: n, then a_1..a_n. A link between towns i and j costs a_i + a_j + |i - j|.
// Output: the least total cost of links that connect all towns.
#include <iostream>
#include <numeric>
#include <tuple>
#include <vector>
// [region solve]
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

// For a side, keep the best and second-best (value, town) pairs coming from different groups.
struct TwoBest {
    std::pair<long long, int> first{4e18, -1}, second{4e18, -1};
    int firstGroup = -1;
    void add(long long value, int town, int group) {
        std::pair<long long, int> item{value, town};
        if (group == firstGroup) {
            if (item < first) first = item;
        } else if (item < first) {
            second = first;
            first = item;
            firstGroup = group;
        } else if (item < second) {
            second = item;
        }
    }
    // The best item that does not come from the given group.
    std::pair<long long, int> avoid(int group) const { return group == firstGroup ? second : first; }
};

long long cheapestHubs(const std::vector<long long>& a) {
    int n = a.size();
    DSU dsu(n);
    long long total = 0;
    int groups = n;
    while (groups > 1) {
        std::vector<int> group(n);
        for (int i = 0; i < n; ++i) group[i] = dsu.find(i);
        // bestEdge[i] = (cost, low town, high town) of the cheapest link from town i to a different group
        using Edge = std::tuple<long long, int, int>;
        std::vector<Edge> bestEdge(n, Edge{4e18, -1, -1});
        TwoBest left;                                       // values a_j - j for towns j < i
        for (int i = 0; i < n; ++i) {
            auto [v, j] = left.avoid(group[i]);
            if (j >= 0) bestEdge[i] = std::min(bestEdge[i], Edge{v + a[i] + i, j, i});
            left.add(a[i] - i, i, group[i]);
        }
        TwoBest right;                                      // values a_j + j for towns j > i
        for (int i = n - 1; i >= 0; --i) {
            auto [v, j] = right.avoid(group[i]);
            if (j >= 0) bestEdge[i] = std::min(bestEdge[i], Edge{v + a[i] - i, i, j});
            right.add(a[i] + i, i, group[i]);
        }
        std::vector<Edge> groupBest(n, Edge{4e18, -1, -1});
        for (int i = 0; i < n; ++i) groupBest[group[i]] = std::min(groupBest[group[i]], bestEdge[i]);
        for (int g = 0; g < n; ++g) {
            auto [cost, lo, hi] = groupBest[g];
            if (lo >= 0 && dsu.unite(lo, hi)) {
                total += cost;
                --groups;
            }
        }
    }
    return total;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << cheapestHubs(a) << "\n";
}
