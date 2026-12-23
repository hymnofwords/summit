// Best group, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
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
    const long long NEG = -(1LL << 60);
    vector<int> par(n + 1, 0), ord = {1};
    for (size_t i = 0; i < ord.size(); ++i)
        for (int v : g[ord[i]])
            if (v != par[ord[i]]) par[v] = ord[i], ord.push_back(v);
    vector<vector<long long>> dp(n + 1);
    long long ans = NEG;
    for (int i = n - 1; i >= 0; --i) {
        int v = ord[i];
        vector<long long> cur = {NEG, val[v]};
        for (int c : g[v]) {
            if (c == par[v]) continue;
            vector<long long> nxt(min((int)cur.size() + (int)dp[c].size() - 2, k) + 1, NEG);
            for (int a = 1; a < (int)cur.size(); ++a) {
                nxt[a] = max(nxt[a], cur[a]);
                for (int b = 1; b < (int)dp[c].size() && a + b <= k; ++b)
                    if (dp[c][b] > NEG) nxt[a + b] = max(nxt[a + b], cur[a] + dp[c][b]);
            }
            cur = nxt;
            vector<long long>().swap(dp[c]);
        }
        if ((int)cur.size() > k) ans = max(ans, cur[k]);
        dp[v] = cur;
    }
    // [endregion]
    printf("%lld\n", ans);
}
