// Pairs in step, contest version.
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
    vector<int> par(n + 1, 0), ord = {1};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    vector<array<long long, 3>> c(n + 1, array<long long, 3>{1, 0, 0});
    long long ans = 0;
    for (int i = n - 1; i > 0; --i) {
        int u = ord[i], v = par[u];
        long long s[3] = {c[u][2], c[u][0], c[u][1]};       // one road further from v
        for (int r = 0; r < 3; ++r) ans += c[v][r] * s[(3 - r) % 3];
        for (int r = 0; r < 3; ++r) c[v][r] += s[r];
    }
    // [endregion]
    printf("%lld\n", ans);
}
