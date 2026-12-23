// Critical tasks, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<long long> d(n + 1);
    for (int v = 1; v <= n; ++v) scanf("%lld", &d[v]);
    vector<vector<int>> g(n + 1);
    vector<int> deg(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        ++deg[b];
    }
    // [region snippet]
    vector<int> ord;
    for (int v = 1; v <= n; ++v)
        if (!deg[v]) ord.push_back(v);
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (--deg[v] == 0) ord.push_back(v);
    vector<long long> st(n + 1), fin(n + 1);
    long long len = 0;
    for (int u : ord) {
        fin[u] = st[u] + d[u];
        len = max(len, fin[u]);
        for (int v : g[u]) st[v] = max(st[v], fin[u]);
    }
    vector<long long> lf(n + 1, len);
    for (int i = n - 1; i >= 0; --i)
        for (int v : g[ord[i]]) lf[ord[i]] = min(lf[ord[i]], lf[v] - d[v]);
    int crit = 0;
    for (int v = 1; v <= n; ++v) crit += lf[v] == fin[v];
    // [endregion]
    printf("%lld %d\n", len, crit);
}
