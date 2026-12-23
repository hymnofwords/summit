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
// value at n of the polynomial of degree < m that takes y[0..m-1] at x = 0, 1, ..., m-1
ll interpolate(const vector<ll>& y, ll n) {
    int m = y.size();
    ll x = n % MOD;
    vector<ll> after(m + 1, 1), invFact(m, 1);
    for (int i = m - 1; i >= 0; --i) after[i] = after[i + 1] * ((x - i + MOD) % MOD) % MOD;   // (x-i)...(x-m+1)
    ll fact = 1;
    for (int i = 1; i < m; ++i) fact = fact * i % MOD;
    invFact[m - 1] = power(fact, MOD - 2);
    for (int i = m - 1; i > 0; --i) invFact[i - 1] = invFact[i] * i % MOD;
    ll before = 1, result = 0;                                                                // (x-0)...(x-i+1)
    for (int i = 0; i < m; ++i) {
        ll term = y[i] * before % MOD * after[i + 1] % MOD * invFact[i] % MOD * invFact[m - 1 - i] % MOD;
        result = (result + ((m - 1 - i) % 2 ? MOD - term : term)) % MOD;                      // sign of the denominator
        before = before * ((x - i + MOD) % MOD) % MOD;
    }
    return result;
}
// sum over i <= n of (1^k + ... + i^k): one more summation, one higher degree, so k+3 samples
ll nestedSum(ll n, int k) {
    vector<ll> y(k + 3, 0);
    ll inner = 0;
    for (int i = 1; i < k + 3; ++i) {
        inner = (inner + power(i, k)) % MOD;
        y[i] = (y[i - 1] + inner) % MOD;
    }
    return interpolate(y, n);
}
// [endregion]
int main() {
    ll n;
    int k;
    cin >> n >> k;
    cout << nestedSum(n, k) << "\n";
}
