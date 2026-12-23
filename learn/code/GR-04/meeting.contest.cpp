// Meeting town, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        scanf("%d %d %lld", &u, &v, &w);
        d[u][v] = min(d[u][v], w);
        d[v][u] = min(d[v][u], w);
    }
    // [region snippet]
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    // [endregion]
    long long best = INF;
    int who = 0;
    for (int c = 1; c <= n; ++c) {
        long long r = *max_element(d[c].begin() + 1, d[c].end());
        if (r >= INF) { puts("NO"); return 0; }
        if (r < best) best = r, who = c;
    }
    printf("%d %lld\n", who, best);
}
