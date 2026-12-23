// Brute force: Floyd-Warshall where a route is worth its dearest road.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    const long long INF = 1e18;
    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, INF));
    for (int v = 1; v <= n; ++v) d[v][v] = 0;
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long w;
        cin >> a >> b >> w;
        d[a][b] = min(d[a][b], w);
        d[b][a] = min(d[b][a], w);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], max(d[i][k], d[k][j]));
    long long t = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j) t += d[i][j];
    cout << t << "\n";
}
