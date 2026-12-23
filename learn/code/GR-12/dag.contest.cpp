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
// number of different shortest paths from s to t (positive weights), mod 1e9+7
ll countShortest(const Graph& g, int s, int t) {
    const ll MOD = 1000000007;
    vector<ll> d = dijkstra(g, s), ways(g.size(), 0);
    vector<int> order(g.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return d[a] < d[b]; });   // topological for the DAG
    ways[s] = 1;
    for (int v : order) {
        if (d[v] == FAR) break;
        for (auto [to, w] : g[v])
            if (d[v] + w == d[to]) ways[to] = (ways[to] + ways[v]) % MOD;       // a DAG edge
    }
    return ways[t];
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    Graph g(n);
    while (m--) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    cout << countShortest(g, 0, n - 1) << "\n";
}
