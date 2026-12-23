#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long countRoutes(int n, const vector<pair<int, int>>& edges) {
    const long long MOD = 1000000007;
    vector<vector<int>> into(n);                   // into[v]: where a flight to v can start
    for (auto [a, b] : edges) into[b].push_back(a);
    vector<vector<long long>> dp(1 << n, vector<long long>(n, 0));
    dp[1][0] = 1;
    for (int mask = 3; mask < (1 << n); mask += 2) {          // city 0 is always visited
        if ((mask >> (n - 1) & 1) && mask != (1 << n) - 1) continue;   // the last city comes only at the end
        for (int v = 1; v < n; ++v) {
            if (!(mask >> v & 1)) continue;
            for (int u : into[v])
                dp[mask][v] = (dp[mask][v] + dp[mask ^ 1 << v][u]) % MOD;
        }
    }
    return dp.back()[n - 1];
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    cout << countRoutes(n, e) << "\n";
}
