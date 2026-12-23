// Brute force: Floyd-Warshall on the constraint graph with a hidden start node 0.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    const long long INF = 4e18;
    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, INF));
    for (int i = 0; i <= n; ++i) d[i][i] = 0;
    for (int i = 1; i <= n; ++i) d[0][i] = 0;
    for (int i = 0; i < m; ++i) { int a, b, c; cin >> a >> b >> c; d[a][b] = min<long long>(d[a][b], c); }
    for (int k = 0; k <= n; ++k) for (int i = 0; i <= n; ++i) for (int j = 0; j <= n; ++j)
        if (d[i][k] < INF && d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    for (int i = 0; i <= n; ++i) if (d[i][i] < 0) { cout << "NO\n"; return 0; }
    long long s = 0;
    for (int i = 1; i <= n; ++i) s += d[0][i];
    cout << s << "\n";
}
