// Best crowd, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> val(n + 1);
    for (int v = 1; v <= n; ++v) scanf("%lld", &val[v]);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // [region snippet]
    vector<int> par(n + 1, 0), ord = {1};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    vector<long long> in = val, out(n + 1, 0);              // in: v chosen, out: v not chosen
    for (int i = n - 1; i > 0; --i) {
        int v = ord[i], p = par[v];
        in[p] += out[v];
        out[p] += max(in[v], out[v]);
    }
    // [endregion]
    printf("%lld\n", max(in[1], out[1]));
}
