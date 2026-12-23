#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// cheapest way to merge neighbouring piles into one; a merge costs the size of the new pile
ll mergeCost(const vector<ll>& a) {
    int n = a.size();
    vector<ll> p(n + 1, 0);
    for (int i = 0; i < n; ++i) p[i + 1] = p[i] + a[i];
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    vector<vector<int>> opt(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) opt[i][i] = i;
    for (int len = 2; len <= n; ++len)
        for (int i = 0, j = len - 1; j < n; ++i, ++j) {
            dp[i][j] = LLONG_MAX;
            int last = min(j - 1, opt[i + 1][j]);
            for (int k = opt[i][j - 1]; k <= last; ++k) {           // only between the two neighbours
                ll value = dp[i][k] + dp[k + 1][j];
                if (value < dp[i][j]) dp[i][j] = value, opt[i][j] = k;
            }
            dp[i][j] += p[j + 1] - p[i];
        }
    return dp[0][n - 1];
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    cout << mergeCost(a) << "\n";
}
