#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Poly = vector<ll>;
// [region poly]
const ll MOD = 998244353;
ll power(ll b, ll e) {
    ll r = 1;
    for (b %= MOD; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
void ntt(Poly& a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j |= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll step = power(3, (MOD - 1) / len);
        if (invert) step = power(step, MOD - 2);
        for (int s = 0; s < n; s += len) {
            ll w = 1;
            for (int k = 0; k < len / 2; ++k, w = w * step % MOD) {
                ll x = a[s + k], y = a[s + k + len / 2] * w % MOD;
                a[s + k] = (x + y) % MOD;
                a[s + k + len / 2] = (x - y + MOD) % MOD;
            }
        }
    }
    if (invert) {
        ll inv = power(n, MOD - 2);
        for (ll& x : a) x = x * inv % MOD;
    }
}
Poly mul(Poly a, Poly b) {                       // coefficients from the constant term upwards
    int need = a.size() + b.size() - 1, size = 1;
    while (size < need) size <<= 1;
    a.resize(size), b.resize(size);
    ntt(a, false), ntt(b, false);
    for (int i = 0; i < size; ++i) a[i] = a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(need);
    return a;
}
// [endregion]
// [region solve]
// g with f * g = 1 modulo x^n; needs f[0] != 0. Newton doubles the number of correct terms
Poly inverse(const Poly& f, int n) {
    Poly g{power(f[0], MOD - 2)};
    for (int len = 2; (int)g.size() < n; len <<= 1) {
        Poly head(f.begin(), f.begin() + min<int>(len, f.size()));
        Poly e = mul(head, g);
        e.resize(len);
        for (ll& x : e) x = (MOD - x) % MOD;
        e[0] = (e[0] + 2) % MOD;                 // e = 2 - f*g
        g = mul(g, e);
        g.resize(len);
    }
    g.resize(n);
    return g;
}
// quotient and remainder of a by b; the last coefficient of b is non-zero
pair<Poly, Poly> divide(const Poly& a, const Poly& b) {
    int n = a.size(), m = b.size();
    Poly r(m - 1, 0);
    if (n < m) {
        copy(a.begin(), a.end(), r.begin());
        return {Poly{}, r};
    }
    int k = n - m + 1;                           // number of quotient coefficients
    Poly ra(a.rbegin(), a.rend()), rb(b.rbegin(), b.rend());
    ra.resize(k);
    Poly q = mul(ra, inverse(rb, k));
    q.resize(k);
    reverse(q.begin(), q.end());
    Poly bq = mul(b, q);
    for (int i = 0; i < m - 1; ++i) r[i] = (a[i] - bq[i] + MOD) % MOD;
    return {q, r};
}
// [endregion]
void print(const Poly& v) {
    for (size_t i = 0; i < v.size(); ++i) cout << (i ? " " : "") << v[i];
    cout << "\n";
}
Poly read(int n) {
    Poly v(n);
    for (ll& x : v) cin >> x;
    return v;
}
int main() {
    int n, m;
    cin >> n >> m;
    Poly a = read(n), b = read(m);
    auto [q, r] = divide(a, b);
    print(q);
    print(r);
}
