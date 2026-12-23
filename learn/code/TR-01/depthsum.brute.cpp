#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    const int INF = 1e9;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 0; i + 1 < n; ++i) { int a, b; scanf("%d %d", &a, &b); d[a][b] = d[b][a] = 1; }
    for (int k = 1; k <= n; ++k) for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int height = 0;
    long long sum = 0;
    for (int v = 1; v <= n; ++v) {
        height = max(height, d[1][v]);
        for (int u = 1; u <= n; ++u) if (d[1][u] == d[1][v] + d[v][u]) ++sum;   // u hangs below v when v lies on the way from 1 to u
    }
    printf("%d %lld\n", height, sum);
}
