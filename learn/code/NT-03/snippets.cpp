// Reusable pieces from the NT-03 article, each checked with asserts. Compiled by the stress harness; prints "snippets ok".
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

// [region mod-basics]
const ll MOD = 1'000'000'007;

// Any integer into 0..MOD-1 (C++ gives a negative remainder for a negative number).
ll residue(ll x) { return (x % MOD + MOD) % MOD; }

// For two residues already in 0..MOD-1 the cheap forms are enough: no % at all for + and -.
ll addMod(ll a, ll b) { a += b; return a >= MOD ? a - MOD : a; }
ll subMod(ll a, ll b) { a -= b; return a < 0 ? a + MOD : a; }
ll mulMod(ll a, ll b) { return a * b % MOD; }           // < 1.0000000140000000049 * 10^18, inside long long
// [endregion]

// [region mulmod128]
// For a modulus up to 10^18 the product no longer fits in 64 bits: use the 128-bit type for the product only.
ull mulMod128(ull a, ull b, ull m) { return (ull)((unsigned __int128)a * b % m); }
// [endregion]

// [region modpow]
// For e >= 0 and 1 <= m < 2^32. A product fits unsigned 64 bits, but may exceed signed long long.
ll powMod(ll base, ll e, ll m) {
    assert(e >= 0 && m > 0 && m < (1LL << 32));
    const ull mod = static_cast<ull>(m);
    ll r = base % m;
    if (r < 0) r += m;
    ull factor = static_cast<ull>(r), result = 1 % mod;
    while (e > 0) {
        if (e & 1) result = result * factor % mod;           // this bit of e is set: take this square
        factor = factor * factor % mod;                          // next square: base^(2^(i+1))
        e >>= 1;
    }
    return static_cast<ll>(result);
}
// [endregion]

// [region modinv]
// Inverse of a modulo a prime p, for a not divisible by p. Fermat: a^(p-1) = 1, so a^(p-2) is the inverse.
ll invMod(ll a, ll p) { return powMod(a, p - 2, p); }
// [endregion]

// [region inv-table]
// inv[1..n] modulo a prime p > n in O(n): from p = (p / i) * i + p % i we get inv[i] = -(p / i) * inv[p % i].
vector<ll> inverseTable(int n, ll p) {
    assert(n >= 0 && n < p && p < (1LL << 32));
    vector<ll> inv(static_cast<size_t>(n) + 1, 0);
    if (!n) return inv;
    inv[1] = 1;
    for (ll i = 2; i <= n; ++i) inv[i] = (p - (p / i) * inv[p % i] % p) % p;
    return inv;
}
// [endregion]

// [region batch-inverse]
// Inverses of many numbers (all nonzero mod p) with ONE power: invert the product, then peel numbers off.
vector<ll> batchInverse(const vector<ll>& v, ll p) {
    // Prime p below 2^31 keeps the signed products within range.
    assert(p >= 2 && p < (1LL << 31));
    auto reduced = [p](ll x) {
        ll r = x % p;
        assert(r != 0);
        return r < 0 ? r + p : r;
    };
    int n = static_cast<int>(v.size());
    vector<ll> prefix(n + 1, 1 % p), out(n);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] * reduced(v[i]) % p;
    ll invAll = powMod(prefix[n], p - 2, p);             // 1 / (v_0 ... v_{n-1})
    for (int i = n - 1; i >= 0; --i) {
        out[i] = invAll * prefix[i] % p;                 // 1 / v_i
        invAll = invAll * reduced(v[i]) % p;                // 1 / (v_0 ... v_{i-1})
    }
    return out;
}
// [endregion]

// [region mint]
// A number that is always kept reduced modulo MOD. All the % work lives in these few lines.
struct Mint {
    static constexpr ll MOD = 1'000'000'007;
    ll v = 0;                                            // invariant: 0 <= v < MOD
    Mint() = default;
    Mint(ll x) : v(((x % MOD) + MOD) % MOD) {}           // any ll in, negatives included
    Mint& operator+=(Mint o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    Mint& operator-=(Mint o) { v -= o.v; if (v < 0) v += MOD; return *this; }
    Mint& operator*=(Mint o) { v = v * o.v % MOD; return *this; }
    Mint power(ll e) const {
        Mint result(1), base = *this;
        for (; e > 0; e >>= 1, base *= base)
            if (e & 1) result *= base;
        return result;
    }
    Mint inverse() const { assert(v != 0); return power(MOD - 2); }      // only for v != 0
    Mint& operator/=(Mint o) { return *this *= o.inverse(); }
    friend Mint operator+(Mint a, Mint b) { return a += b; }
    friend Mint operator-(Mint a, Mint b) { return a -= b; }
    friend Mint operator*(Mint a, Mint b) { return a *= b; }
    friend Mint operator/(Mint a, Mint b) { return a /= b; }
    friend bool operator==(Mint a, Mint b) { return a.v == b.v; }
    friend ostream& operator<<(ostream& os, Mint a) { return os << a.v; }
    friend istream& operator>>(istream& is, Mint& a) { ll x; if (is >> x) a = Mint(x); return is; }
};
// [endregion]

int main() {
    // mod-basics
    assert(residue(-1) == MOD - 1 && residue(MOD) == 0 && residue(-MOD) == 0 && residue(5) == 5);
    assert(addMod(MOD - 1, 1) == 0 && addMod(MOD - 1, MOD - 1) == MOD - 2);
    assert(subMod(0, 1) == MOD - 1 && subMod(5, 5) == 0);
    assert(mulMod(MOD - 1, MOD - 1) == 1);
    // mulmod128
    assert(mulMod128(1000000000000000000ULL, 1000000000000000000ULL, 999999999999999989ULL) == (ull)((unsigned __int128)1000000000000000000ULL * 1000000000000000000ULL % 999999999999999989ULL));
    assert(mulMod128(13, 11, 17) == 7);
    // modpow
    assert(powMod(3999999999LL, 2, 4000000000LL) == 1);
    assert(powMod(-1, 3, 4294967295LL) == 4294967294LL);
    assert(inverseTable(0, 7).size() == 1);
    assert(batchInverse({-2, 3}, 7) == vector<ll>({3, 5}));
    istringstream empty;
    Mint original(7);
    assert(!(empty >> original) && original.v == 7);
    assert(powMod(3, 13, 1000) == 323 && powMod(2, 10, 1000) == 24 && powMod(5, 0, 7) == 1 && powMod(5, 0, 1) == 0);
    assert(powMod(2, 1'000'000'006, MOD) == 1);          // Fermat
    assert(powMod(-2, 3, 11) == 3);                      // (-8) mod 11
    for (ll a = 1; a < 50; ++a) for (ll e = 0; e < 40; ++e) { ll r = 1; for (ll i = 0; i < e; ++i) r = r * a % 1009; assert(powMod(a, e, 1009) == r); }
    // modinv
    for (ll a : {1LL, 2LL, 3LL, 123456789LL, MOD - 1}) assert(a * invMod(a, MOD) % MOD == 1);
    assert(invMod(6, 17) == 3 && invMod(2, MOD) == 500000004);
    // inv-table
    auto t = inverseTable(1000, MOD);
    for (ll i = 1; i <= 1000; ++i) assert(i * t[i] % MOD == 1);
    auto t2 = inverseTable(12, 13);
    for (ll i = 1; i <= 12; ++i) assert(i * t2[i] % 13 == 1);
    // batch-inverse
    vector<ll> v = {2, 3, 4, 5, 999999999, 12345};
    auto bi = batchInverse(v, MOD);
    for (size_t i = 0; i < v.size(); ++i) assert(v[i] * bi[i] % MOD == 1);
    // mint
    Mint a(-1), b(MOD + 5);
    assert(a.v == MOD - 1 && b.v == 5);
    assert((a + b).v == 4 && (b - a).v == 6 && (a * a).v == 1);
    assert((Mint(6) / Mint(3)).v == 2 && (Mint(1) / Mint(2)).v == 500000004);
    assert(Mint(2).power(10).v == 1024 && Mint(7).power(0).v == 1);
    assert(Mint(123456789) * Mint(123456789).inverse() == Mint(1));
    cout << "snippets ok\n";
}
