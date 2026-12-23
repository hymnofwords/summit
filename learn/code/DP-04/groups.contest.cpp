#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    // [region snippet]
    vector<long long> v(1 << n, 0), dp(1 << n, 0);
    for (int g = 1; g < (1 << n); ++g) {
        int low = __builtin_ctz(g);
        v[g] = v[g & (g - 1)];
        for (int r = g & (g - 1); r; r &= r - 1) v[g] += c[low][__builtin_ctz(r)];
    }
    for (int m = 1; m < (1 << n); ++m) {
        int low = m & -m, rest = m ^ low;
        dp[m] = LLONG_MIN;
        for (int sub = rest;; sub = (sub - 1) & rest) {    // the group that holds the lowest person
            dp[m] = max(dp[m], v[sub | low] + dp[rest ^ sub]);
            if (!sub) break;
        }
    }
    // [endregion]
    cout << dp.back() << "\n";
}
