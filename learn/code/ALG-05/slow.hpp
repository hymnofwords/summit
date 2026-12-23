#pragma once
#include "series.hpp"
// The O(n^2) methods. Each one finds coefficient i from the ones before it.

// [region slow-inverse]
inline Poly slow_inverse(const Poly& a, int n) {
    Poly b(n, 0);
    int first = inverse(a[0]);
    for (int i = 0; i < n; ++i) {
        int rest = i == 0 ? 1 : 0;                    // coefficient i of a*b must equal this
        for (int j = 1; j <= i && j < static_cast<int>(a.size()); ++j) rest = sub(rest, mul(a[j], b[i - j]));
        b[i] = mul(rest, first);
    }
    return b;
}
// [endregion]

// [region slow-logexp]
// From b = exp f we get b' = f' b. Read off coefficient i-1 on both sides.
inline Poly slow_exp(const Poly& f, int n) {
    Poly b(n, 0);
    b[0] = 1;
    for (int i = 1; i < n; ++i) {
        int total = 0;
        for (int k = 1; k <= i && k < static_cast<int>(f.size()); ++k) total = add(total, mul(mul(k, f[k]), b[i - k]));
        b[i] = mul(total, inverse(i));
    }
    return b;
}

// The same equation solved for f when b is given (b[0] == 1).
inline Poly slow_log(const Poly& b, int n) {
    Poly f(n, 0);
    auto at = [&](int i) { return i < static_cast<int>(b.size()) ? b[i] : 0; };
    for (int i = 1; i < n; ++i) {
        int total = mul(i, at(i));
        for (int k = 1; k < i; ++k) total = sub(total, mul(mul(k, f[k]), at(i - k)));
        f[i] = mul(total, inverse(i));
    }
    return f;
}
// [endregion]

// [region slow-sqrt]
// Coefficient i of b*b is 2*b[0]*b[i] plus products of earlier terms.
inline Poly slow_sqrt(const Poly& a, int n) {
    Poly b(n, 0);
    b[0] = 1;
    for (int i = 1; i < n; ++i) {
        int rest = i < static_cast<int>(a.size()) ? a[i] : 0;
        for (int j = 1; j < i; ++j) rest = sub(rest, mul(b[j], b[i - j]));
        b[i] = mul(rest, inverse(2));
    }
    return b;
}
// [endregion]

// [region slow-divide]
inline std::pair<Poly, Poly> long_divide(Poly a, Poly b) {
    trim(a);
    trim(b);
    if (a.size() < b.size()) return {Poly{}, a};
    int lead = inverse(b.back()), m = static_cast<int>(b.size());
    Poly q(a.size() - b.size() + 1, 0);
    for (int i = static_cast<int>(q.size()) - 1; i >= 0; --i) {
        q[i] = mul(a[i + m - 1], lead);               // kill the highest remaining term
        for (int j = 0; j < m; ++j) a[i + j] = sub(a[i + j], mul(q[i], b[j]));
    }
    a.resize(m - 1);
    trim(a);
    return {q, a};
}
// [endregion]
