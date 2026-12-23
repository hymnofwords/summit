// Downstream trip, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long c;
        scanf("%d %d %lld", &a, &b, &c);
        adj[a].push_back({b, c});
    }
    // [region snippet]
    const long long INF = LLONG_MAX / 4;
    vector<long long> d(n + 1, INF);
    d[1] = 0;
    for (int v = 1; v <= n; ++v)
        if (d[v] < INF)
            for (auto [u, c] : adj[v]) d[u] = min(d[u], d[v] + c);
    // [endregion]
    printf("%lld\n", d[n] >= INF ? -1 : d[n]);
}
