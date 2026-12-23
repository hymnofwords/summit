#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
// [region snippet]
const int MOD = 998244353;                                // 119 * 2^23 + 1, primitive root 3
ll power(ll b, ll e, ll m = MOD) {
    ll r = 1;
    for (b %= m; e; e >>= 1, b = b * b % m)
        if (e & 1) r = r * b % m;
    return r;
}
void ntt(vector<int>& a, bool invert, int mod = MOD, int g = 3) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len *= 2) {
        ll w = power(g, (mod - 1) / len, mod);            // a root of unity of order len
        if (invert) w = power(w, mod - 2, mod);
        for (int i = 0; i < n; i += len) {
            ll z = 1;
            for (int k = 0; k < len / 2; ++k, z = z * w % mod) {
                int u = a[i + k], v = a[i + k + len / 2] * z % mod;
                a[i + k] = (u + v) % mod;
                a[i + k + len / 2] = (u - v + mod) % mod;
            }
        }
    }
    if (invert) {
        ll inv = power(n, mod - 2, mod);
        for (int& x : a) x = x * inv % mod;
    }
}
vector<int> convolve(vector<int> a, vector<int> b, int mod = MOD, int g = 3) {
    int size = a.size() + b.size() - 1, n = 1;
    while (n < size) n *= 2;
    a.resize(n), b.resize(n);
    ntt(a, false, mod, g), ntt(b, false, mod, g);
    for (int i = 0; i < n; ++i) a[i] = (ll)a[i] * b[i] % mod;
    ntt(a, true, mod, g);
    a.resize(size);
    return a;
}
// convolution modulo any m up to 10^9+7: three NTT primes, then the Chinese remainder theorem
vector<int> convolveAny(const vector<int>& a, const vector<int>& b, int m) {
    const int p1 = 998244353, p2 = 985661441, p3 = 754974721;          // roots 3, 3, 11
    vector<int> x = a, y = b;
    auto run = [&](int p, int g) {
        vector<int> u(x.size()), v(y.size());
        for (size_t i = 0; i < x.size(); ++i) u[i] = x[i] % p;
        for (size_t i = 0; i < y.size(); ++i) v[i] = y[i] % p;
        return convolve(u, v, p, g);
    };
    auto r1 = run(p1, 3), r2 = run(p2, 3), r3 = run(p3, 11);
    ll inv12 = power(p1, p2 - 2, p2), inv123 = power((ll)p1 * p2 % p3, p3 - 2, p3);
    vector<int> out(r1.size());
    for (size_t i = 0; i < r1.size(); ++i) {                             // Garner's method
        ll t = (r2[i] - r1[i] + p2) % p2 * inv12 % p2;
        ll x12 = r1[i] + (ll)p1 * t;                                     // exact modulo p1 p2
        ll s = (r3[i] - x12 % p3 + p3) % p3 * inv123 % p3;
        out[i] = (x12 + (__int128)p1 * p2 * s) % m;
    }
    return out;
}
// [endregion]
int main() {
    int n, m, mod;
    cin >> n >> m >> mod;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    for (int x : convolveAny(a, b, mod)) cout << x << " ";
    cout << "\n";
}
