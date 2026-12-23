#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
const ll INF = LLONG_MAX / 4;
using Graph = vector<vector<pair<int, ll>>>;          // g[v] = {neighbour, weight}

// improve d by walking along edges: d[u] = min(d[u], d[v] + w)
void spread(const Graph& g, vector<ll>& d) {
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> q;
    for (int v = 0; v < (int)g.size(); ++v)
        if (d[v] < INF) q.push({d[v], v});
    while (!q.empty()) {
        auto [dist, v] = q.top();
        q.pop();
        if (dist > d[v]) continue;
        for (auto [to, w] : g[v])
            if (dist + w < d[to]) d[to] = dist + w, q.push({d[to], to});
    }
}
// dp[mask][v] = cheapest tree that contains vertex v and the terminals in mask
vector<vector<ll>> steinerTable(const Graph& g, const vector<int>& terminal) {
    int n = g.size(), k = terminal.size();
    vector<vector<ll>> dp(1 << k, vector<ll>(n, INF));
    for (int i = 0; i < k; ++i) dp[1 << i][terminal[i]] = 0;
    for (int mask = 1; mask < (1 << k); ++mask) {
        for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask) {
            if (sub < (mask ^ sub)) continue;          // each split once
            for (int v = 0; v < n; ++v)
                dp[mask][v] = min(dp[mask][v], dp[sub][v] + dp[mask ^ sub][v]);   // two trees meet at v
        }
        spread(g, dp[mask]);                           // then the meeting point walks to v
    }
    return dp;
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    Graph g(n);
    while (m--) {
        int a, b;
        ll w;
        cin >> a >> b >> w;
        g[a].push_back({b, w}), g[b].push_back({a, w});
    }
    vector<int> terminal(k);
    for (int& t : terminal) cin >> t;
    ll best = INF;
    auto dp = steinerTable(g, terminal);
    for (ll x : dp.back()) best = min(best, x);
    cout << (best < INF ? best : -1) << "\n";
}
