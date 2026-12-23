#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// permutations of 1..n (n = length + 1) whose neighbours follow the pattern of < and >, mod 1e9+7
ll countPattern(const string& s) {
    const ll MOD = 1000000007;
    vector<ll> dp = {1};                                        // dp[j]: last element is the j-th smallest so far
    for (char c : s) {
        int m = dp.size();
        vector<ll> pre(m + 1, 0), next(m + 1, 0);
        for (int j = 0; j < m; ++j) pre[j + 1] = (pre[j] + dp[j]) % MOD;
        for (int j = 0; j <= m; ++j)                            // insert a new last element of rank j
            next[j] = c == '<' ? pre[j] : (pre[m] - pre[j] + MOD) % MOD;
        dp = move(next);
    }
    ll total = 0;
    for (ll x : dp) total = (total + x) % MOD;
    return total;
}
// [endregion]
int main() {
    string s;
    cin >> s;
    cout << countPattern(s) << "\n";
}
