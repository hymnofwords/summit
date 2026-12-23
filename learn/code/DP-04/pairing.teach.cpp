#include <bits/stdc++.h>
using namespace std;
// [region solve]
long long bestPairing(const vector<vector<long long>>& s) {
    int n = s.size();
    vector<long long> dp(1 << n, LLONG_MIN);       // dp[mask]: best total when exactly these are paired
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n) - 1; ++mask) {
        if (dp[mask] == LLONG_MIN) continue;
        int i = __builtin_ctz(~mask);              // the lowest person still alone must be paired now
        for (int j = i + 1; j < n; ++j)
            if (!(mask >> j & 1)) {
                int next = mask | 1 << i | 1 << j;
                dp[next] = max(dp[next], dp[mask] + s[i][j]);
            }
    }
    return dp.back();
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    cout << bestPairing(c) << "\n";
}
