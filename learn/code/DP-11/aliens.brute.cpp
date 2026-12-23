#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (ll& y : a) cin >> y;
    vector<vector<ll>> dp(k + 1, vector<ll>(n + 1, LLONG_MAX / 4));
    dp[0][0] = 0;
    for (int g = 1; g <= k; ++g)
        for (int i = g; i <= n; ++i) {
            ll s = 0;
            for (int j = i - 1; j >= g - 1; --j) s += a[j], dp[g][i] = min(dp[g][i], dp[g - 1][j] + s * s);
        }
    cout << dp[k][n] << "\n";
}
