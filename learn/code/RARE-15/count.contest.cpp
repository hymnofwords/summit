#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Edge {
    int a, b;
    ll w;
};
int findRoot(vector<int>& p, int x) {
    while (p[x] != x) x = p[x] = p[p[x]];
    return x;
}
// one run of random contraction on a connected graph: returns {weight, side of each vertex}
pair<ll, vector<int>> contractOnce(int n, const vector<Edge>& edges, mt19937_64& rng) {
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    for (int groups = n; groups > 2; --groups) {
        ll total = 0;                                    // only edges between different groups count
        for (auto& e : edges)
            if (findRoot(parent, e.a) != findRoot(parent, e.b)) total += e.w;
        ll pick = rng() % total;                         // choose an edge in proportion to its weight
        for (auto& e : edges) {
            int x = findRoot(parent, e.a), y = findRoot(parent, e.b);
            if (x == y) continue;
            if (pick < e.w) { parent[x] = y; break; }
            pick -= e.w;
        }
    }
    ll weight = 0;
    for (auto& e : edges)
        if (findRoot(parent, e.a) != findRoot(parent, e.b)) weight += e.w;
    vector<int> side(n);
    for (int v = 0; v < n; ++v) side[v] = findRoot(parent, v) != findRoot(parent, 0);
    return {weight, side};
}
// number of different minimum cuts of a connected graph, correct with very high probability
int countMinCuts(int n, const vector<Edge>& edges) {
    mt19937_64 rng(12345);
    ll best = LLONG_MAX;
    set<vector<int>> cuts;                               // vertex 0 is always on side 0
    for (int trial = 0; trial < 3000; ++trial) {
        auto [weight, side] = contractOnce(n, edges, rng);
        if (weight < best) best = weight, cuts.clear();
        if (weight == best) cuts.insert(side);
    }
    return cuts.size();
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.a >> e.b >> e.w;
    cout << countMinCuts(n, edges) << "\n";
}
