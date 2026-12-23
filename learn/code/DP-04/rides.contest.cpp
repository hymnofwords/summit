#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long x;
    cin >> n >> x;
    vector<long long> w(n);
    for (auto& v : w) cin >> v;
    // [region snippet]
    vector<pair<int, long long>> dp(1 << n, {INT_MAX, 0});
    dp[0] = {1, 0};
    for (int m = 1; m < (1 << n); ++m)
        for (int s = m; s; s &= s - 1) {
            int p = __builtin_ctz(s);
            auto t = dp[m ^ 1 << p];
            if (t.second + w[p] > x) t = {t.first + 1, w[p]};
            else t.second += w[p];
            dp[m] = min(dp[m], t);
        }
    // [endregion]
    cout << (n ? dp.back().first : 0) << "\n";
}
