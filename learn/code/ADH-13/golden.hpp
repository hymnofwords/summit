#pragma once
#include <bits/stdc++.h>

// [region golden]
// Smallest value of a function that falls and then rises on [lo, hi]. `steps` fixes the question count.
template <class F>
std::pair<double, double> goldenMinimum(F f, double lo, double hi, int steps) {
    const double r = (std::sqrt(5.0) - 1) / 2;               // 0.618..., and r * r = 1 - r
    double a = hi - r * (hi - lo), b = lo + r * (hi - lo);
    double fa = f(a), fb = f(b);
    for (int i = 0; i < steps; ++i) {
        if (fa <= fb) {                                      // keep [lo, b]; the old a becomes the new b
            hi = b; b = a; fb = fa;
            a = hi - r * (hi - lo); fa = f(a);
        } else {                                             // keep [a, hi]; the old b becomes the new a
            lo = a; a = b; fa = fb;
            b = lo + r * (hi - lo); fb = f(b);
        }
    }
    return fa <= fb ? std::pair{a, fa} : std::pair{b, fb};
}
// [endregion]
