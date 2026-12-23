#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> a(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < m; ++i) { int u, v; scanf("%d %d", &u, &v); a[u][v] = a[v][u] = 1; }
    for (int v = 1; v <= n; ++v) {
        int count = 0;
        for (int w = 1; w <= n; ++w) {
            if (w == v || a[v][w]) continue;
            for (int x = 1; x <= n; ++x) if (a[v][x] && a[x][w]) { ++count; break; }
        }
        printf("%d%c", count, v < n ? ' ' : '\n');
    }
}
