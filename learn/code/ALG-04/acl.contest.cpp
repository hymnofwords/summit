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
// the polynomial p raised to the k-th power modulo x^(limit+1), by repeated squaring
vector<int> polyPower(vector<int> p, int k, int limit) {
    vector<int> result{1};
    for (; k; k >>= 1) {
        if (k & 1) result = convolve(result, p);
        if (k > 1) p = convolve(p, p);
        if ((int)result.size() > limit + 1) result.resize(limit + 1);
        if ((int)p.size() > limit + 1) p.resize(limit + 1);
    }
    result.resize(limit + 1, 0);
    return result;
}
// [endregion]
int main() {
    int faces, k, limit;
    cin >> faces >> k >> limit;
    vector<int> die(faces + 1, 1);
    die[0] = 0;
    for (int x : polyPower(die, k, limit)) cout << x << " ";
    cout << "\n";
}
