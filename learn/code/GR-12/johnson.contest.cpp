#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
using Graph = vector<vector<pair<int, ll>>>;
const ll FAR = LLONG_MAX / 4;
vector<ll> dijkstra(const Graph& g, int s) {
    vector<ll> d(g.size(), FAR);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    d[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [x, v] = pq.top();
        pq.pop();
        if (x != d[v]) continue;
        for (auto [to, w] : g[v])
            if (x + w < d[to]) d[to] = x + w, pq.push({x + w, to});
    }
    return d;
}
// all pairs shortest paths with negative edges; empty result if a negative cycle exists
vector<vector<ll>> johnson(int n, const vector<array<ll, 3>>& e) {
    vector<ll> h(n, 0);                                         // Bellman-Ford from an extra source to every node
    bool changed = true;
    for (int round = 0; round <= n && changed; ++round) {
        changed = false;
        for (auto [u, v, w] : e)
            if (h[u] + w < h[v]) h[v] = h[u] + w, changed = true;
    }
    if (changed) return {};
    Graph g(n);
    for (auto [u, v, w] : e) g[u].push_back({(int)v, w + h[u] - h[v]});   // never negative
    vector<vector<ll>> all;
    for (int s = 0; s < n; ++s) {
        vector<ll> d = dijkstra(g, s);
        for (int v = 0; v < n; ++v)
            if (d[v] != FAR) d[v] += h[v] - h[s];               // undo the shift
        all.push_back(d);
    }
    return all;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<ll, 3>> e(m);
    for (auto& [u, v, w] : e) cin >> u >> v >> w;
    auto d = johnson(n, e);
    if (d.empty()) cout << "negative cycle\n";
    for (auto& row : d) {
        for (ll x : row) x == FAR ? cout << "x " : cout << x << " ";
        cout << "\n";
    }
}
