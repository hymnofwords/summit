#pragma once
#include "series.hpp"

// [region fit]
struct Fit {
    bool found;
    int degree;            // -1 for the zero polynomial
    Poly start;            // start[j] = j-th difference at position 0
};

// values[i] = p(i) mod MOD. Accepts a polynomial only if at least `spare` differences
// beyond its degree exist and all vanish.
inline Fit fit_polynomial(Poly row, int spare) {
    Poly start;
    while (static_cast<int>(row.size()) >= spare) {
        bool flat = true;
        for (int v : row) flat = flat && v == 0;
        if (flat) return {true, static_cast<int>(start.size()) - 1, start};
        start.push_back(row[0]);
        for (std::size_t i = 0; i + 1 < row.size(); ++i) row[i] = sub(row[i + 1], row[i]);
        row.pop_back();
    }
    return {false, -1, {}};
}
// [endregion]

// [region predict]
// Newton's forward formula: p(N) = sum of start[j] * C(N, j).
inline int predict(const Fit& fit, unsigned long long N) {
    int x = static_cast<int>(N % MOD), choose = 1, total = 0;
    for (std::size_t j = 0; j < fit.start.size(); ++j) {
        total = add(total, mul(fit.start[j], choose));
        choose = mul(mul(choose, sub(x, static_cast<int>(j))), inverse(static_cast<int>(j) + 1));
    }
    return total;
}
// [endregion]
