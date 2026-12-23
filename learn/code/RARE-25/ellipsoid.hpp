// The ellipsoid method in the plane: a different way to minimise a convex function, used as a referee.
#pragma once
#include <algorithm>
#include <cmath>

struct Cut {
    double value, gx, gy;   // f here and one subgradient
};

template <class Function>
double ellipsoid_min(Function f, double cx, double cy, double radius) {
    long double a = radius * radius, b = 0, c = radius * radius;   // shape matrix [[a, b], [b, c]]
    double best = f(cx, cy).value;
    for (int round = 0; round < 2000; ++round) {
        Cut cut = f(cx, cy);
        best = std::min(best, cut.value);
        long double hx = a * cut.gx + b * cut.gy, hy = b * cut.gx + c * cut.gy;
        long double q = cut.gx * hx + cut.gy * hy;
        if (!(q > 1e-22)) break;            // nothing left to gain
        long double root = std::sqrt(q);
        cx -= double(hx / root / 3);
        cy -= double(hy / root / 3);
        long double k = 4.0L / 3, t = 2.0L / 3 / q;
        long double na = k * (a - t * hx * hx), nb = k * (b - t * hx * hy), nc = k * (c - t * hy * hy);
        a = na, b = nb, c = nc;
    }
    return best;
}
