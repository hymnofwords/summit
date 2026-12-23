#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// maximum flow by pushing excess downhill, highest labels not required for correctness
ll maxflow(int n, const vector<tuple<int, int, int>>& es, int s, int t) {
    vector<vector<ll>> c(n, vector<ll>(n, 0));
    for (auto [u, v, w] : es) c[u][v] += w;
    vector<ll> excess(n, 0);
    vector<int> h(n, 0);
    h[s] = n;
    auto push = [&](int u, int v, ll f) { c[u][v] -= f, c[v][u] += f, excess[u] -= f, excess[v] += f; };
    for (int v = 0; v < n; ++v)
        if (c[s][v] > 0) push(s, v, c[s][v]);            // saturate everything leaving the source
    for (bool active = true; active;) {
        active = false;
        for (int u = 0; u < n; ++u) {
            if (u == s || u == t || excess[u] == 0) continue;
            active = true;
            int low = INT_MAX;
            for (int v = 0; v < n && excess[u] > 0; ++v)
                if (c[u][v] > 0) {
                    if (h[u] == h[v] + 1) push(u, v, min(excess[u], c[u][v]));
                    if (c[u][v] > 0) low = min(low, h[v]);
                }
            if (excess[u] > 0 && low != INT_MAX) h[u] = max(h[u], low + 1);    // relabel
        }
    }
    return excess[t];
}
// [endregion]
int main() {
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    vector<tuple<int, int, int>> es(m);
    for (auto& [u, v, c] : es) cin >> u >> v >> c;
    cout << maxflow(n, es, s, t) << "\n";
}
