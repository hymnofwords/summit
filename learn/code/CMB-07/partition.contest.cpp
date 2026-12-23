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
// number of ways to write n as a sum of positive integers, order ignored (pentagonal number theorem)
vector<ll> partitions(int n) {
    vector<ll> p(n + 1, 0);
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int k = 1;; ++k) {
            int g1 = k * (3 * k - 1) / 2, g2 = k * (3 * k + 1) / 2;
            if (g1 > i) break;
            ll term = (p[i - g1] + (g2 <= i ? p[i - g2] : 0)) % MOD;
            p[i] = (p[i] + (k % 2 ? term : MOD - term)) % MOD;     // signs go + + - - + + ...
        }
    return p;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    cout << partitions(n)[n] << "\n";
}
