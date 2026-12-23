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
// necklaces of length n with k colours, counted up to rotation: average the fixed colourings
ll necklaces(int n, ll k) {
    ll sum = 0;
    for (int r = 0; r < n; ++r) sum = (sum + power(k, gcd(r, n))) % MOD;   // rotation by r has gcd(r,n) cycles
    return sum * inverse(n) % MOD;
}
// [endregion]
int main() {
    int n;
    ll k;
    cin >> n >> k;
    cout << necklaces(n, k) << "\n";
}
