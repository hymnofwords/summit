#pragma once
#include "series.hpp"

// [region shift]
// Coefficients of f(x + c), given those of f. Needs a.size() < MOD.
inline Poly taylor_shift(const Poly& a, int c) {
    int n = static_cast<int>(a.size());
    if (n == 0) return {};
    Poly fact(n, 1), inv(n, 1);
    for (int i = 1; i < n; ++i) fact[i] = mul(fact[i - 1], i);
    inv[n - 1] = inverse(fact[n - 1]);
    for (int i = n - 1; i > 0; --i) inv[i - 1] = mul(inv[i], i);
    Poly left(n), right(n);
    int cp = 1;
    for (int i = 0; i < n; ++i) {
        left[n - 1 - i] = mul(a[i], fact[i]);          // reversed, so j - i becomes a sum
        right[i] = mul(cp, inv[i]);                    // c^i / i!
        cp = mul(cp, c);
    }
    Poly product = multiply(left, right), result(n);
    for (int i = 0; i < n; ++i) result[i] = mul(product[n - 1 - i], inv[i]);
    return result;
}
// [endregion]

// [region slow-shift]
// Horner's scheme: start from the top coefficient, multiply by (x + c), add the next one.
inline Poly slow_shift(const Poly& a, int c) {
    Poly r;
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
        r.insert(r.begin(), 0);                        // times x
        for (std::size_t j = 0; j + 1 < r.size(); ++j) r[j] = add(r[j], mul(c, r[j + 1]));  // plus c times old
        r[0] = add(r[0], a[i]);
    }
    return r;
}
// [endregion]
