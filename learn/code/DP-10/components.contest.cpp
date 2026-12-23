#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// permutations of 1..n whose sum of |neighbour differences| is at most limit, mod 1e9+7
ll countSmooth(int n, int limit) {
    const ll MOD = 1000000007;
    if (n == 1) return 1;
    // dp[c][e][s]: c blocks, e of the two ends of the row already fixed, s = cost paid so far
    vector<vector<array<ll, 3>>> dp(n + 2, vector<array<ll, 3>>(limit + 1, {0, 0, 0})), next = dp;
    dp[0][0][0] = 1;
    for (int i = 1; i <= n; ++i) {                              // values arrive in increasing order
        for (auto& row : next)
            for (auto& cell : row) cell = {0, 0, 0};
        for (int c = 0; c < i; ++c)
            for (int s = 0; s <= limit; ++s)
                for (int e = 0; e < 3; ++e) {
                    if (!dp[c][s][e]) continue;
                    int open = 2 * c - e;                       // sides still waiting for a larger neighbour
                    int t = i == 1 ? s : s + open;              // each open side grows by one step
                    if (t > limit) continue;
                    ll v = dp[c][s][e];
                    auto add = [&](int nc, int ne, ll ways) { next[nc][t][ne] = (next[nc][t][ne] + v * ways) % MOD; };
                    add(c + 1, e, c + 1 - e);                   // a new block strictly inside
                    if (c) add(c, e, 2 * c - e);                // glue to one side of a block
                    if (c > 1) add(c - 1, e, c - 1);            // join two neighbouring blocks
                    for (int k = 0; k < 2 - e; ++k) {
                        add(c + 1, e + 1, 1);                   // a new block at a free end of the row
                        if (c) add(c, e + 1, 1);                // extend the end block to the row's end
                    }
                }
        swap(dp, next);
    }
    ll total = 0;
    for (int s = 0; s <= limit; ++s) total = (total + dp[1][s][2]) % MOD;
    return total;
}
// [endregion]
int main() {
    int n, limit;
    cin >> n >> limit;
    cout << countSmooth(n, limit) << "\n";
}
