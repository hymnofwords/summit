// Brute force: Floyd-Warshall, then test each road against the cheapest total.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    const long long INF = 4e18;
    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, INF));
    vector<array<long long, 3>> e(m);
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (auto& x : e) { cin >> x[0] >> x[1] >> x[2]; d[x[0]][x[1]] = min(d[x[0]][x[1]], x[2]); d[x[1]][x[0]] = min(d[x[1]][x[0]], x[2]); }
    for (int k = 1; k <= n; ++k) for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j)
        if (d[i][k] < INF && d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int ans = 0;
    if (d[1][n] < INF)
        for (auto& x : e) {
            bool on = false;
            for (int dir = 0; dir < 2; ++dir) {
                long long u = dir ? x[1] : x[0], v = dir ? x[0] : x[1];
                if (d[1][u] < INF && d[v][n] < INF && d[1][u] + x[2] + d[v][n] == d[1][n]) on = true;
            }
            ans += on;
        }
    cout << ans << "\n";
}
