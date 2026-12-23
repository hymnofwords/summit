#pragma once
#include "series.hpp"

// [region any-points]
// Value at x of the unique polynomial of degree < n through (xs[i], ys[i]). xs distinct. O(n^2).
inline int lagrange_any(const Poly& xs, const Poly& ys, int x) {
    int n = static_cast<int>(xs.size()), total = 0;
    for (int i = 0; i < n; ++i) {
        int top = ys[i], bottom = 1;
        for (int j = 0; j < n; ++j) {
            if (j == i) continue;
            top = mul(top, sub(x, xs[j]));            // zero when x is another sample point
            bottom = mul(bottom, sub(xs[i], xs[j]));  // makes the i-th term exactly ys[i] at xs[i]
        }
        total = add(total, mul(top, inverse(bottom)));
    }
    return total;
}
// [endregion]

// [region consecutive]
// Same, for sample points 0, 1, ..., n-1 (n >= 1, n < MOD). O(n log MOD).
inline int lagrange_consecutive(const Poly& ys, long long x) {
    int n = static_cast<int>(ys.size()), at = static_cast<int>(((x % MOD) + MOD) % MOD);
    Poly after(n + 1, 1), fact(n, 1);
    for (int i = n - 1; i >= 0; --i) after[i] = mul(after[i + 1], sub(at, i));   // product (x-i)...(x-n+1)
    for (int i = 1; i < n; ++i) fact[i] = mul(fact[i - 1], i);
    int before = 1, total = 0;                                                    // product x(x-1)...(x-i+1)
    for (int i = 0; i < n; ++i) {
        int bottom = mul(fact[i], fact[n - 1 - i]);
        if ((n - 1 - i) % 2) bottom = sub(0, bottom);                             // negative factors
        total = add(total, mul(mul(ys[i], mul(before, after[i + 1])), inverse(bottom)));
        before = mul(before, sub(at, i));
    }
    return total;
}
// [endregion]
