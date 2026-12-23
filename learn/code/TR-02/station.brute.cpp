// Brute force: try every town as the station.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> mk(n + 1);
    for (int v = 1; v <= n; ++v) cin >> mk[v];
    const int INF = 1000;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        d[a][b] = d[b][a] = 1;
    }
    for (int m = 1; m <= n; ++m)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][m] + d[m][j]);
    int best = INF;
    for (int s = 1; s <= n; ++s) {
        int worst = 0;
        for (int u = 1; u <= n; ++u)
            if (mk[u]) worst = max(worst, d[s][u]);
        best = min(best, worst);
    }
    cout << best << "\n";
}
