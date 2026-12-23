#pragma once
#include "series.hpp"

// [region kitamasa]
// a[i] = c[0]*a[i-1] + ... + c[k-1]*a[i-k]; first holds a[0..k-1]. Returns a[n]. O(k^2 log n).
inline int kitamasa(const Poly& c, const Poly& first, unsigned long long n) {
    int k = static_cast<int>(c.size());
    if (k == 0) return 0;                              // the all-zero sequence
    auto times = [&](const Poly& p, const Poly& q) {   // p*q modulo x^k - c0 x^(k-1) - ... - c(k-1)
        Poly r(2 * k - 1, 0);
        for (int i = 0; i < k; ++i)
            for (int j = 0; j < k; ++j) r[i + j] = add(r[i + j], mul(p[i], q[j]));
        for (int i = 2 * k - 2; i >= k; --i)           // rewrite x^i using the rule, highest first
            for (int j = 1; j <= k; ++j) r[i - j] = add(r[i - j], mul(r[i], c[j - 1]));
        r.resize(k);
        return r;
    };
    auto shift_one = [&](Poly p) {                     // multiply by x
        int top = p[k - 1];
        for (int i = k - 1; i > 0; --i) p[i] = p[i - 1];
        p[0] = 0;
        for (int j = 1; j <= k; ++j) p[k - j] = add(p[k - j], mul(top, c[j - 1]));
        return p;
    };
    Poly r(k, 0);
    r[0] = 1;                                          // x^0
    for (int bit = 63; bit >= 0; --bit) {              // read n from its top bit
        r = times(r, r);
        if ((n >> bit) & 1) r = shift_one(r);
    }
    int answer = 0;
    for (int i = 0; i < k; ++i) answer = add(answer, mul(r[i], first[i]));
    return answer;
}
// [endregion]

// [region fast]
// The same with NTT products and fast remainder. O(k log k log n).
inline int kitamasa_fast(const Poly& c, const Poly& first, unsigned long long n) {
    int k = static_cast<int>(c.size());
    if (k == 0) return 0;
    Poly rule(k + 1, 0);                               // lowest coefficient first
    rule[k] = 1;
    for (int j = 1; j <= k; ++j) rule[k - j] = sub(0, c[j - 1]);
    Poly r{1};
    for (int bit = 63; bit >= 0; --bit) {
        r = multiply(r, r);
        if ((n >> bit) & 1) r.insert(r.begin(), 0);    // multiply by x
        r = divide(r, rule).second;
    }
    int answer = 0;
    for (std::size_t i = 0; i < r.size(); ++i) answer = add(answer, mul(r[i], first[i]));
    return answer;
}
// [endregion]
