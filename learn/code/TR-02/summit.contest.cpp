// Peaks, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> val(n + 1);
    for (int v = 1; v <= n; ++v) scanf("%d", &val[v]);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    // [region snippet]
    vector<int> par(n + 1, 0), ord = {1}, hi(n + 1, INT_MIN);
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    int peaks = 0;
    for (int i = n - 1; i >= 0; --i) {                      // children are met before their parents
        int v = ord[i];
        peaks += val[v] > hi[v];
        if (par[v]) hi[par[v]] = max({hi[par[v]], hi[v], val[v]});
    }
    // [endregion]
    printf("%d\n", peaks);
}
