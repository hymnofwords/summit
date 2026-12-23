#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> g(n, vector<int>(n, 0));
    while (m--) { int u, v; scanf("%d %d", &u, &v); --u; --v; g[u][v] = g[v][u] = 1; }
    int best = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        bool ok = true;
        for (int i = 0; i < n && ok; ++i) if (mask >> i & 1)
            for (int j = i + 1; j < n && ok; ++j) if ((mask >> j & 1) && !g[i][j]) ok = false;
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    printf("%d\n", best);
}
