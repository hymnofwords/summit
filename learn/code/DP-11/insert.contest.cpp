#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// permutations of 1..n whose neighbours follow the pattern ('I' rise, 'D' fall), modulo 1e9+7
ll countPattern(const string& s) {
    const ll MOD = 1000000007;
    vector<ll> dp{1};                                     // dp[r] = prefixes whose last element has rank r
    for (char ch : s) {
        int len = dp.size();
        vector<ll> pre(len + 1, 0), next(len + 1, 0);
        for (int r = 0; r < len; ++r) pre[r + 1] = (pre[r] + dp[r]) % MOD;
        for (int r = 0; r <= len; ++r)                    // the rank of the new element among len + 1
            next[r] = ch == 'I' ? pre[r] : (pre[len] - pre[r] + MOD) % MOD;
        dp = next;
    }
    return accumulate(dp.begin(), dp.end(), 0LL) % MOD;
}
// [endregion]
int main() {
    int n;
    string s;
    cin >> n;
    if (n > 1) cin >> s;
    cout << countPattern(s) << "\n";
}
