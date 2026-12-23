#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// C(n, k) modulo p^e, p prime (Granville's method); table size is p^e
ll binomialPrimePower(ll n, ll k, ll p, int e) {
    if (k < 0 || k > n) return 0;
    ll q = 1;
    for (int i = 0; i < e; ++i) q *= p;
    vector<ll> pre(q + 1, 1);                                 // product of 1..i skipping multiples of p
    for (ll i = 1; i <= q; ++i) pre[i] = i % p ? pre[i - 1] * i % q : pre[i - 1];
    auto power = [&](ll b, ll x) {
        ll r = 1 % q;
        for (b %= q; x; x >>= 1, b = b * b % q)
            if (x & 1) r = r * b % q;
        return r;
    };
    auto unit = [&](ll m) {                                   // m! with every factor p removed, mod q
        ll r = 1 % q;
        for (; m; m /= p) r = r * power(pre[q], m / q) % q * pre[m % q] % q;
        return r;
    };
    auto legendre = [&](ll m) {                               // exponent of p in m!
        ll v = 0;
        while (m /= p) v += m;
        return v;
    };
    ll v = legendre(n) - legendre(k) - legendre(n - k);
    ll denom = unit(k) * unit(n - k) % q;
    ll inverse = power(denom, q / p * (p - 1) - 1);           // Euler: unit^(phi(q) - 1)
    return unit(n) * inverse % q * power(p, v) % q;
}
// [endregion]
int main() {
    ll n, k, p;
    int e;
    cin >> n >> k >> p >> e;
    cout << binomialPrimePower(n, k, p, e) << "\n";
}
