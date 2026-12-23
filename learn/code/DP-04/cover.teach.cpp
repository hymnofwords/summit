#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long cheapestTeam(int m, const vector<long long>& cost, const vector<int>& has) {
    vector<long long> dp(1 << m, LLONG_MAX);       // dp[mask]: cheapest team covering at least these skills
    dp[0] = 0;
    for (int mask = 0; mask < (1 << m); ++mask) {
        if (dp[mask] == LLONG_MAX) continue;
        for (size_t p = 0; p < cost.size(); ++p) {
            int next = mask | has[p];
            dp[next] = min(dp[next], dp[mask] + cost[p]);
        }
    }
    return dp.back() == LLONG_MAX ? -1 : dp.back();
}
// [endregion]
int main() {
    int m, n;
    cin >> m >> n;
    vector<long long> cost(n);
    vector<int> has(n, 0);
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> cost[i] >> k;
        while (k--) { int s; cin >> s; has[i] |= 1 << (s - 1); }
    }
    cout << cheapestTeam(m, cost, has) << "\n";
}
