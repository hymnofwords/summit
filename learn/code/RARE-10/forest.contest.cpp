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
// every group must be connected inside itself; groups may share a tree or stay apart
ll steinerForest(const Graph& g, const vector<int>& terminal, const vector<int>& group, int groups) {
    int k = terminal.size();
    auto dp = steinerTable(g, terminal);
    vector<ll> best(1 << groups, INF);
    best[0] = 0;
    for (int set = 1; set < (1 << groups); ++set) {
        int mask = 0;
        for (int i = 0; i < k; ++i)
            if (set >> group[i] & 1) mask |= 1 << i;
        best[set] = *min_element(dp[mask].begin(), dp[mask].end());      // one tree for all of them
        for (int sub = (set - 1) & set; sub > 0; sub = (sub - 1) & set)
            best[set] = min(best[set], best[sub] + best[set ^ sub]);      // or several trees
    }
    return best.back() < INF ? best.back() : -1;
}
// [endregion]
int main() {
    int n, m, pairs;
    cin >> n >> m >> pairs;
    Graph g(n);
    while (m--) {
        int a, b;
        ll w;
        cin >> a >> b >> w;
        g[a].push_back({b, w}), g[b].push_back({a, w});
    }
    vector<int> terminal, group;
    for (int i = 0; i < pairs; ++i) {
        int a, b;
        cin >> a >> b;
        terminal.push_back(a), group.push_back(i);
        terminal.push_back(b), group.push_back(i);
    }
    cout << steinerForest(g, terminal, group, pairs) << "\n";
}
