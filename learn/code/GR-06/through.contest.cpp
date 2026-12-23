// Routes through a town, contest version.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;

int main() {
    int n, m, c;
    scanf("%d %d %d", &n, &m, &c);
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
    vector<long long> f(n + 1), b(n + 1);
    f[1] = 1;
    b[n] = 1;
    for (int u : ord)
        for (int v : g[u]) f[v] = (f[v] + f[u]) % MOD;
    for (int i = n - 1; i >= 0; --i)
        for (int v : g[ord[i]]) b[ord[i]] = (b[ord[i]] + b[v]) % MOD;
    // [endregion]
    printf("%lld\n", f[c] * b[c] % MOD);
}
