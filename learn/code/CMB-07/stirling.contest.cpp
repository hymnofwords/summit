#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
ll inverse(ll a) { return power(a, MOD - 2); }
// partitions of n labelled items: into exactly k blocks (Stirling, second kind), and in total (Bell)
vector<vector<ll>> stirling2(int n) {
    vector<vector<ll>> s(n + 1, vector<ll>(n + 1, 0));
    s[0][0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int k = 1; k <= i; ++k) s[i][k] = (s[i - 1][k - 1] + k * s[i - 1][k]) % MOD;   // alone, or join a block
    return s;
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    auto s = stirling2(n);
    ll bell = 0;
    for (ll x : s[n]) bell = (bell + x) % MOD;
    cout << s[n][k] << " " << bell << "\n";
}
