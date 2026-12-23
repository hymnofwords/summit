#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
ll inverse(ll a) { return power(a, MOD - 2); }
int main() {
    ll a, N, x, y;
    cin >> a >> N >> x >> y;
    ll p = x * inverse(y) % MOD, q = (1 - p + MOD) % MOD, ip = inverse(p);
    vector<ll> h(N + 1, 0);
    h[1] = 1;
    for (ll i = 1; i < N; ++i) h[i + 1] = (h[i] - q * h[i - 1] % MOD + MOD) % MOD * ip % MOD;
    cout << h[a] * inverse(h[N]) % MOD << "\n";
}
