#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, M;
    scanf("%d %d", &n, &M);
    int maxT = 60;                                   // |p_i - i| sums to at most n * n / 2 <= 50
    vector<vector<long long>> dp(1 << n, vector<long long>(maxT + 1, 0));
    dp[0][0] = 1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int pos = __builtin_popcount(mask) + 1;      // the next position to fill
        if (pos > n) continue;
        for (int t = 0; t <= maxT; ++t) {
            if (!dp[mask][t]) continue;
            for (int v = 1; v <= n; ++v) {
                if (mask >> (v - 1) & 1) continue;
                int nt = t + abs(v - pos);
                if (nt <= maxT) dp[mask | 1 << (v - 1)][nt] += dp[mask][t];
            }
        }
    }
    long long ans = 0;
    for (int t = 0; t <= min(M, maxT); ++t) ans += dp[(1 << n) - 1][t];
    printf("%lld\n", ans);
}
