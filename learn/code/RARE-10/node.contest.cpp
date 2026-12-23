#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
const ll INF = LLONG_MAX / 4;
// cheapest connected set of vertices holding all terminals, when vertices (not edges) cost money
ll cheapestSet(const vector<vector<int>>& g, const vector<ll>& cost, const vector<int>& terminal) {
    int n = g.size(), k = terminal.size();
    vector<vector<ll>> dp(1 << k, vector<ll>(n, INF));
    for (int i = 0; i < k; ++i) dp[1 << i][terminal[i]] = cost[terminal[i]];
    for (int mask = 1; mask < (1 << k); ++mask) {
        for (int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask)
            for (int v = 0; v < n; ++v)
                dp[mask][v] = min(dp[mask][v], dp[sub][v] + dp[mask ^ sub][v] - cost[v]);   // v paid twice
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> q;
        for (int v = 0; v < n; ++v)
            if (dp[mask][v] < INF) q.push({dp[mask][v], v});
        while (!q.empty()) {
            auto [dist, v] = q.top();
            q.pop();
            if (dist > dp[mask][v]) continue;
            for (int to : g[v])
                if (dist + cost[to] < dp[mask][to]) dp[mask][to] = dist + cost[to], q.push({dp[mask][to], to});
        }
    }
    ll best = INF;
    for (ll x : dp.back()) best = min(best, x);
    return best < INF ? best : -1;
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<ll> cost(n);
    for (ll& c : cost) cin >> c;
    vector<vector<int>> g(n);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b), g[b].push_back(a);
    }
    vector<int> terminal(k);
    for (int& t : terminal) cin >> t;
    cout << cheapestSet(g, cost, terminal) << "\n";
}
