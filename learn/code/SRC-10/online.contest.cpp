#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
const ll MOD = 998244353;
ll power(ll b, ll e) {
    ll r = 1;
    for (; e > 0; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}
void ntt(vector<ll>& a, bool invert) {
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
// f[0] = 1 and f[i] = sum of g[j] * f[i - j] for 1 <= j <= i; g[0] is unused
vector<ll> online(const vector<ll>& g) {
    int n = g.size();
    vector<ll> f(n, 0);
    f[0] = 1;
    function<void(int, int)> solve = [&](int lo, int hi) {
        if (hi - lo == 1) return;                       // f[lo] has received every contribution
        int mid = (lo + hi) / 2;
        solve(lo, mid);
        int size = 1;
        while (size < hi - lo) size <<= 1;
        vector<ll> a(size, 0), b(size, 0);
        for (int i = lo; i < mid; ++i) a[i - lo] = f[i];
        for (int i = 1; i < hi - lo; ++i) b[i] = g[i];
        ntt(a, false), ntt(b, false);
        for (int i = 0; i < size; ++i) a[i] = a[i] * b[i] % MOD;
        ntt(a, true);
        for (int i = mid; i < hi; ++i) f[i] = (f[i] + a[i - lo]) % MOD;   // left half feeds the right half
        solve(mid, hi);
    };
    solve(0, n);
    return f;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> g(n, 0);
    for (int i = 1; i < n; ++i) cin >> g[i];
    for (ll x : online(g)) cout << x << " ";
    cout << "\n";
}
