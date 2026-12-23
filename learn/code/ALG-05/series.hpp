#pragma once
#include <algorithm>
#include <utility>
#include <vector>

// [region field]
constexpr int MOD = 998244353;                       // 119 * 2^23 + 1; 3 is a primitive root
using Poly = std::vector<int>;                       // Poly[i] is the coefficient of x^i, in 0..MOD-1

inline int add(int a, int b) { a += b; return a >= MOD ? a - MOD : a; }
inline int sub(int a, int b) { a -= b; return a < 0 ? a + MOD : a; }
inline int mul(int a, int b) { return static_cast<int>(1LL * a * b % MOD); }
inline int power(int a, unsigned long long e) {
    int r = 1;
    for (; e; e >>= 1, a = mul(a, a))
        if (e & 1) r = mul(r, a);
    return r;
}
inline int inverse(int a) { return power(a, MOD - 2); }   // a must not be 0

inline Poly cut(Poly a, int n) { a.resize(n); return a; }  // keep terms below x^n (pads with 0)
// [endregion]

// [region ntt]
inline void ntt(Poly& a, bool invert) {
    int n = static_cast<int>(a.size());
    for (int i = 1, j = 0; i < n; ++i) {              // bit-reversal order
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len *= 2) {
        int step = power(3, (MOD - 1) / len);
        if (invert) step = inverse(step);
        std::vector<int> w(len / 2, 1);
        for (int j = 1; j < len / 2; ++j) w[j] = mul(w[j - 1], step);
        for (int i = 0; i < n; i += len)
            for (int j = 0; j < len / 2; ++j) {
                int u = a[i + j], v = mul(a[i + j + len / 2], w[j]);
                a[i + j] = add(u, v);
                a[i + j + len / 2] = sub(u, v);
            }
    }
    if (invert) {
        int scale = inverse(n);
        for (int& x : a) x = mul(x, scale);
    }
}

// Full product; length a.size() + b.size() - 1. Fine up to length 2^23.
inline Poly multiply(Poly a, Poly b) {
    if (a.empty() || b.empty()) return {};
    int need = static_cast<int>(a.size() + b.size()) - 1;
    if (std::min(a.size(), b.size()) <= 32) {          // schoolbook wins for tiny inputs
        Poly c(need, 0);
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j) c[i + j] = add(c[i + j], mul(a[i], b[j]));
        return c;
    }
    int n = 1;
    while (n < need) n *= 2;
    a.resize(n);
    b.resize(n);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < n; ++i) a[i] = mul(a[i], b[i]);
    ntt(a, true);
    a.resize(need);
    return a;
}
// [endregion]

// [region inverse]
// First n coefficients of 1/a. Needs a[0] != 0.
inline Poly series_inverse(const Poly& a, int n) {
    Poly b{inverse(a[0])};                            // correct modulo x^1
    for (int len = 1; len < n; len *= 2) {
        int next = 2 * len;
        Poly head(a.begin(), a.begin() + std::min<int>(next, static_cast<int>(a.size())));
        Poly t = cut(multiply(head, b), next);        // a*b = 1 + x^len * E
        for (int& x : t) x = sub(0, x);
        t[0] = add(t[0], 2);                          // 2 - a*b
        b = cut(multiply(b, t), next);                // now correct modulo x^next
    }
    return cut(b, n);
}
// [endregion]

// [region calculus]
inline Poly derivative(const Poly& a) {
    Poly d;
    for (std::size_t i = 1; i < a.size(); ++i) d.push_back(mul(static_cast<int>(i), a[i]));
    return d;
}

inline Poly integral(const Poly& a) {                 // constant term 0
    int n = static_cast<int>(a.size());
    Poly inv(n + 1, 1), r(n + 1, 0);
    for (int i = 2; i <= n; ++i) inv[i] = mul(MOD - MOD / i, inv[MOD % i]);
    for (int i = 0; i < n; ++i) r[i + 1] = mul(a[i], inv[i + 1]);
    return r;
}
// [endregion]

// [region log]
// First n >= 1 coefficients of log a. Needs a[0] == 1.
inline Poly series_log(const Poly& a, int n) {
    Poly head = cut(a, n);
    Poly q = cut(multiply(derivative(head), series_inverse(head, n)), n - 1);   // a'/a
    return integral(q);
}
// [endregion]

// [region exp]
// First n >= 1 coefficients of exp f. Needs f[0] == 0.
inline Poly series_exp(const Poly& f, int n) {
    Poly b{1};
    for (int len = 1; len < n; len *= 2) {
        int next = 2 * len;
        Poly t = series_log(b, next);                 // how far b is from the answer
        for (int i = 0; i < next; ++i) t[i] = sub(i < static_cast<int>(f.size()) ? f[i] : 0, t[i]);
        t[0] = add(t[0], 1);                          // 1 + f - log b
        b = cut(multiply(b, t), next);
    }
    return cut(b, n);
}
// [endregion]

// [region sqrt]
// The square root with constant term 1. Needs a[0] == 1.
inline Poly series_sqrt(const Poly& a, int n) {
    Poly b{1};
    int half = inverse(2);
    for (int len = 1; len < n; len *= 2) {
        int next = 2 * len;
        Poly q = cut(multiply(cut(a, next), series_inverse(b, next)), next);   // a / b
        b.resize(next);
        for (int i = 0; i < next; ++i) b[i] = mul(add(b[i], q[i]), half);      // average
    }
    return cut(b, n);
}
// [endregion]

// [region pow]
// First n >= 1 coefficients of a^k. k may be huge; 0^0 is taken as 1.
inline Poly series_pow(const Poly& a, unsigned long long k, int n) {
    Poly r(n, 0);
    if (k == 0) { r[0] = 1; return r; }
    int s = 0;                                        // lowest power with a nonzero coefficient
    while (s < static_cast<int>(a.size()) && a[s] == 0) ++s;
    if (s == static_cast<int>(a.size())) return r;
    if (s > 0 && k >= static_cast<unsigned long long>((n + s - 1) / s)) return r;   // s*k >= n
    int shift = static_cast<int>(s * k), m = n - shift;
    if (m <= 0) return r;
    int c = a[s], ci = inverse(c);
    Poly b(a.begin() + s, a.end());
    for (int& x : b) x = mul(x, ci);                  // constant term is now 1
    Poly l = series_log(b, m);
    for (int& x : l) x = mul(x, static_cast<int>(k % MOD));
    Poly e = series_exp(l, m);
    int scale = power(c, k % (MOD - 1));              // Fermat: reduce by MOD - 1, not MOD
    for (int i = 0; i < m; ++i) r[shift + i] = mul(e[i], scale);
    return r;
}
// [endregion]

// [region divide]
inline void trim(Poly& a) {
    while (!a.empty() && a.back() == 0) a.pop_back();
}

// Returns {quotient, remainder} with a = q*b + r and deg r < deg b. b must not be zero.
inline std::pair<Poly, Poly> divide(Poly a, Poly b) {
    trim(a);
    trim(b);
    if (a.size() < b.size()) return {Poly{}, a};
    int m = static_cast<int>(a.size() - b.size()) + 1;        // number of quotient terms
    Poly ra(a.rbegin(), a.rend()), rb(b.rbegin(), b.rend());
    Poly q = cut(multiply(cut(ra, m), series_inverse(rb, m)), m);
    std::reverse(q.begin(), q.end());
    Poly qb = multiply(q, b), r(b.size() - 1);
    for (std::size_t i = 0; i < r.size(); ++i) r[i] = sub(a[i], qb[i]);
    trim(r);
    return {q, r};
}
// [endregion]
