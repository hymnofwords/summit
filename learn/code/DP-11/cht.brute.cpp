#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    ll C;
    cin >> n >> C;
    vector<ll> x(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> x[i];
    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < i; ++j) dp[i] = min(dp[i], dp[j] + (x[i] - x[j]) * (x[i] - x[j]) + C);
    cout << dp[n] << "\n";
}
