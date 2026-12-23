// Busiest town, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // [region snippet]
    vector<int> par(n + 1, 0), ord = {1}, sz(n + 1, 1);
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    for (int i = n - 1; i > 0; --i) sz[par[ord[i]]] += sz[ord[i]];
    long long best = -1;
    int who = 0;
    for (int v = 1; v <= n; ++v) {
        long long sq = 0;
        for (int c : g[v]) {
            long long s = c == par[v] ? n - sz[v] : sz[c];
            sq += s * s;
        }
        long long uses = ((long long)(n - 1) * (n - 1) - sq) / 2 + (n - 1);
        if (uses > best) best = uses, who = v;
    }
    // [endregion]
    printf("%lld %d\n", best, who);
}
