#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    const int INF = 1e9;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 0; i + 1 < n; ++i) { int a, b; scanf("%d %d", &a, &b); d[a][b] = d[b][a] = 1; e.push_back({a, b}); }
    for (int k = 1; k <= n; ++k) for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    for (int v = 2; v <= n; ++v) {
        int p = 0;
        for (auto [a, b] : e) { if (a == v && d[1][b] == d[1][v] - 1) p = b; if (b == v && d[1][a] == d[1][v] - 1) p = a; }
        printf(v > 2 ? " %d" : "%d", p);
    }
    puts("");
}
