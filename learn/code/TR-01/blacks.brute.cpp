#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d", &n);
    vector<int> c(n + 1, 0);
    for (int v = 1; v <= n; ++v) scanf("%d", &c[v]);
    const int INF = 1e9;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 0; i + 1 < n; ++i) { int a, b; scanf("%d %d", &a, &b); d[a][b] = d[b][a] = 1; }
    for (int k = 1; k <= n; ++k) for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    scanf("%d", &q);
    while (q--) {
        int v, s = 0;
        scanf("%d", &v);
        for (int u = 1; u <= n; ++u) if (d[1][u] == d[1][v] + d[v][u]) s += c[u];
        printf("%d\n", s);
    }
}
