#include <bits/stdc++.h>
using namespace std;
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
    // [region snippet]
    vector<long long> dp(1 << m, LLONG_MAX / 2);
    dp[0] = 0;
    for (int p = 0; p < n; ++p)                    // people one by one, each used at most once
        for (int s = (1 << m) - 1; s >= 0; --s)
            dp[s | has[p]] = min(dp[s | has[p]], dp[s] + cost[p]);
    // [endregion]
    cout << (dp.back() >= LLONG_MAX / 2 ? -1 : dp.back()) << "\n";
}
