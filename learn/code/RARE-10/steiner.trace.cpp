#include <bits/stdc++.h>
using namespace std;
using ll = long long;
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
int main() {
    Graph g(4);
    auto edge = [&](int a, int b, ll w) { g[a].push_back({b, w}), g[b].push_back({a, w}); };
    edge(0, 3, 4), edge(1, 3, 4), edge(2, 3, 4), edge(0, 1, 7), edge(1, 2, 7), edge(0, 2, 7);
    auto dp = steinerTable(g, {0, 1, 2});
    puts("| terminals | v = 0 | v = 1 | v = 2 | v = 3 (hub) |\n|:---:|:---:|:---:|:---:|:---:|");
    const char* name[] = {"", "A", "B", "A B", "C", "A C", "B C", "A B C"};
    for (int mask : {1, 2, 4, 3, 5, 6, 7}) {
        printf("| %s |", name[mask]);
        for (ll x : dp[mask]) printf(" %lld |", x);
        puts("");
    }
}
