// Brute force: Floyd-Warshall where a route is worth its dearest road.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, q;
    cin >> n >> m >> q;
    const int INF = 1e9;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    for (int v = 1; v <= n; ++v) d[v][v] = 0;
    for (int i = 0; i < m; ++i) {
        int a, b, w;
        cin >> a >> b >> w;
        d[a][b] = min(d[a][b], w);
        d[b][a] = min(d[b][a], w);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], max(d[i][k], d[k][j]));
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << (d[a][b] == INF ? -1 : d[a][b]) << "\n";
    }
}
