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
// tree[node] is the product of (x - point) over the points in that node
void build(vector<Poly>& tree, const Poly& xs, int node, int lo, int hi) {
    if (hi - lo == 1) {
        tree[node] = {(MOD - xs[lo]) % MOD, 1};
        return;
    }
    int mid = (lo + hi) / 2;
    build(tree, xs, 2 * node, lo, mid);
    build(tree, xs, 2 * node + 1, mid, hi);
    tree[node] = mul(tree[2 * node], tree[2 * node + 1]);
}
// r already has the same values as the original polynomial at every point of this node
void down(const vector<Poly>& tree, const Poly& xs, int node, int lo, int hi, const Poly& r, Poly& out) {
    if (hi - lo <= 16) {                         // small block: Horner is faster than more divisions
        for (int p = lo; p < hi; ++p) {
            ll value = 0;
            for (int i = (int)r.size() - 1; i >= 0; --i) value = (value * xs[p] + r[i]) % MOD;
            out[p] = value;
        }
        return;
    }
    int mid = (lo + hi) / 2;
    down(tree, xs, 2 * node, lo, mid, divide(r, tree[2 * node]).second, out);
    down(tree, xs, 2 * node + 1, mid, hi, divide(r, tree[2 * node + 1]).second, out);
}
Poly evaluate(const Poly& f, const Poly& xs) {
    int m = xs.size();
    vector<Poly> tree(4 * m);
    build(tree, xs, 1, 0, m);
    Poly out(m);
    down(tree, xs, 1, 0, m, divide(f, tree[1]).second, out);
    return out;
}
// [endregion]
// [region solve]
// the polynomial of degree below m through (xs[i], ys[i]); the xs are distinct modulo MOD
Poly interpolate(const Poly& xs, const Poly& ys) {
    int m = xs.size();
    vector<Poly> tree(4 * m);
    build(tree, xs, 1, 0, m);
    Poly slope(m);
    for (int i = 1; i <= m; ++i) slope[i - 1] = tree[1][i] * i % MOD;     // derivative of the root product
    Poly w = evaluate(slope, xs);
    function<Poly(int, int, int)> up = [&](int node, int lo, int hi) -> Poly {
        if (hi - lo == 1) return Poly{ys[lo] * power(w[lo], MOD - 2) % MOD};
        int mid = (lo + hi) / 2;
        Poly a = mul(up(2 * node, lo, mid), tree[2 * node + 1]);         // each side times the other product
        Poly b = mul(up(2 * node + 1, mid, hi), tree[2 * node]);
        for (size_t i = 0; i < a.size(); ++i) a[i] = (a[i] + b[i]) % MOD;
        return a;
    };
    return up(1, 0, m);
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
    int m;
    cin >> m;
    Poly xs = read(m), ys = read(m);
    print(interpolate(xs, ys));
}
