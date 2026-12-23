#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// dp[i] = min over j < i of dp[j] + (h[i] - h[j])^2 + c, written as a line for every j
ll cheapest(const vector<ll>& h, ll c) {
    int n = h.size();
    vector<ll> dp(n, 0), m(n), b(n);
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            ll best = LLONG_MAX;
            for (int j = 0; j < i; ++j) best = min(best, m[j] * h[i] + b[j]);
            dp[i] = best + h[i] * h[i] + c;
        }
        m[i] = -2 * h[i];
        b[i] = dp[i] + h[i] * h[i];
    }
    return dp[n - 1];
}
// [endregion]
int main() {
    int n;
    ll c;
    cin >> n >> c;
    vector<ll> h(n);
    for (auto& x : h) cin >> x;
    cout << cheapest(h, c) << "\n";
}
