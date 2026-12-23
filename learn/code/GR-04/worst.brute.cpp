// Brute force: Floyd-Warshall with (max, min) in place of (+, min).
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    const long long INF = 4e18;
    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 0; i < m; ++i) { int u, v; long long w; cin >> u >> v >> w; d[u][v] = min(d[u][v], w); d[v][u] = min(d[v][u], w); }
    for (int k = 1; k <= n; ++k) for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j)
        d[i][j] = min(d[i][j], max(d[i][k], d[k][j]));
    cout << (d[1][n] == INF ? -1 : d[1][n]) << "\n";
}
