#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    // [region snippet]
    vector<long long> dp(1 << n, LLONG_MAX);
    dp[0] = 0;
    for (int m = 1; m < (1 << n); ++m) {           // pull: the last worker took one of the jobs in m
        int w = __builtin_popcount(m) - 1;
        for (int rest = m; rest; rest &= rest - 1) {
            int j = __builtin_ctz(rest);
            dp[m] = min(dp[m], dp[m ^ 1 << j] + c[w][j]);
        }
    }
    // [endregion]
    cout << dp.back() << "\n";
}
