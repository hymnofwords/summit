#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Edge { int to; ll w; };
// cheapest route from s to t when up to k edges may be taken for free
ll freeRides(const vector<vector<Edge>>& g, int s, int t, int k) {
    int n = g.size();
    vector<ll> dist(n * (k + 1), LLONG_MAX);                    // state (node, tickets used)
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    auto relax = [&](int state, ll d) {
        if (d < dist[state]) dist[state] = d, pq.push({d, state});
    };
    relax(s * (k + 1), 0);
    while (!pq.empty()) {
        auto [d, state] = pq.top();
        pq.pop();
        if (d != dist[state]) continue;                         // stale entry
        int v = state / (k + 1), used = state % (k + 1);
        if (v == t) return d;                                   // first arrival at t, any layer
        for (auto [to, w] : g[v]) {
            relax(to * (k + 1) + used, d + w);                  // pay
            if (used < k) relax(to * (k + 1) + used + 1, d);    // ride free, move up a layer
        }
    }
    return -1;
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<Edge>> g(n);
    while (m--) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    cout << freeRides(g, 0, n - 1, k) << "\n";
}
