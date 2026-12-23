// Brute force: the centres are the towns whose farthest town is as near as possible.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    const int INF = 1000;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        d[a][b] = d[b][a] = 1;
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    vector<int> ecc(n + 1, 0);
    int best = INF;
    for (int v = 1; v <= n; ++v) {
        for (int u = 1; u <= n; ++u) ecc[v] = max(ecc[v], d[v][u]);
        best = min(best, ecc[v]);
    }
    bool first = true;
    for (int v = 1; v <= n; ++v)
        if (ecc[v] == best) {
            cout << (first ? "" : " ") << v;
            first = false;
        }
    cout << "\n";
}
