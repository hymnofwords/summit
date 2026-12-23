#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// cut a (non-negative) into exactly k blocks, minimising the sum of squared block sums
ll minSquares(const vector<ll>& a, int k) {
    int n = a.size();
    vector<ll> p(n + 1, 0);
    for (int i = 0; i < n; ++i) p[i + 1] = p[i] + a[i];
    auto solve = [&](ll penalty) {                              // any number of blocks, each costs a penalty
        vector<pair<ll, int>> dp(n + 1, {LLONG_MAX, 0});
        dp[0] = {0, 0};
        for (int i = 1; i <= n; ++i)
            for (int j = 0; j < i; ++j) {
                ll s = p[i] - p[j];
                dp[i] = min(dp[i], {dp[j].first + s * s + penalty, dp[j].second + 1});   // ties: fewer blocks
            }
        return dp[n];
    };
    ll lo = 0, hi = p[n] * p[n] + 1;
    while (lo < hi) {                                           // smallest penalty that uses at most k blocks
        ll mid = lo + (hi - lo) / 2;
        if (solve(mid).second <= k) hi = mid;
        else lo = mid + 1;
    }
    return solve(lo).first - lo * k;
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << minSquares(a, k) << "\n";
}
