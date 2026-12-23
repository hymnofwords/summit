// Richest route down, contest version.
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
    vector<long long> sum(n + 1);
    vector<int> par(n + 1, 0), st = {1};
    sum[1] = val[1];
    long long best = sum[1];
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (int v : g[u])
            if (v != par[u]) par[v] = u, sum[v] = sum[u] + val[v], best = max(best, sum[v]), st.push_back(v);
    }
    // [endregion]
    printf("%lld\n", best);
}
