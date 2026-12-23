// Warehouse, contest version.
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
    vector<int> par(n + 1, 0), ord = {1}, dep(n + 1, 0), sz(n + 1, 1);
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], dep[v] = dep[ord[i]] + 1, ord.push_back(v);
    for (int i = n - 1; i > 0; --i) sz[par[ord[i]]] += sz[ord[i]];
    vector<long long> tot(n + 1, 0);
    for (int v = 1; v <= n; ++v) tot[1] += dep[v];
    long long best = tot[1];
    for (int i = 1; i < n; ++i) {
        int v = ord[i];
        tot[v] = tot[par[v]] + n - 2 * sz[v];
        best = min(best, tot[v]);
    }
    // [endregion]
    printf("%lld\n", best);
}
