#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// same problem, but charge a fee per block and search for the fee that yields k blocks
ll splitCost(const vector<ll>& a, int k) {
    int n = a.size();
    vector<ll> p(n + 1, 0);
    for (int i = 0; i < n; ++i) p[i + 1] = p[i] + a[i];
    auto run = [&](ll fee) {                              // (cheapest cost with fees, fewest blocks achieving it)
        vector<pair<ll, int>> dp(n + 1, {LLONG_MAX / 4, 0});
        dp[0] = {0, 0};
        for (int i = 1; i <= n; ++i)
            for (int j = 0; j < i; ++j) {
                ll s = p[i] - p[j];
                dp[i] = min(dp[i], {dp[j].first + s * s + fee, dp[j].second + 1});
            }
        return dp[n];
    };
    ll lo = 0, hi = 2 * p[n] * p[n] + 1;                  // a fee this large forces one block
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (run(mid).second <= k) hi = mid;               // fees high enough to use at most k blocks
        else lo = mid + 1;
    }
    return run(lo).first - lo * k;                        // k lies on this tangent line
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (ll& y : a) cin >> y;
    cout << splitCost(a, k) << "\n";
}
