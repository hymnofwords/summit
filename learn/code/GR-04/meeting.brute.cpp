// Brute force: a simple Dijkstra from every town.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    const long long INF = 4e18;
    vector<vector<long long>> w(n + 1, vector<long long>(n + 1, INF));
    for (int i = 0; i < m; ++i) { int u, v; long long c; cin >> u >> v >> c; w[u][v] = min(w[u][v], c); w[v][u] = min(w[v][u], c); }
    long long bestR = INF; int who = 0;
    for (int c = 1; c <= n; ++c) {
        vector<long long> d(n + 1, INF); vector<bool> done(n + 1, false);
        d[c] = 0;
        for (int it = 0; it < n; ++it) {
            int v = -1;
            for (int u = 1; u <= n; ++u) if (!done[u] && d[u] < INF && (v == -1 || d[u] < d[v])) v = u;
            if (v == -1) break;
            done[v] = true;
            for (int u = 1; u <= n; ++u) if (w[v][u] < INF && d[v] + w[v][u] < d[u]) d[u] = d[v] + w[v][u];
        }
        long long r = 0;
        for (int v = 1; v <= n; ++v) r = max(r, d[v]);
        if (r == INF) { cout << "NO\n"; return 0; }
        if (r < bestR) bestR = r, who = c;
    }
    cout << who << " " << bestR << "\n";
}
