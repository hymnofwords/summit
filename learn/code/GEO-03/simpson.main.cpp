#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region fixed]
// integral of f from a to b with 2 * half strips; exact for polynomials up to degree 3
template <class F>
double simpson(F f, double a, double b, int half) {
    double h = (b - a) / (2 * half), sum = f(a) + f(b);
    for (int i = 1; i < 2 * half; ++i) sum += f(a + i * h) * (i % 2 ? 4 : 2);
    return sum * h / 3;
}
// [endregion]
// [region adaptive]
template <class F>
double refine(F& f, double a, double fa, double m, double fm, double b, double fb,
              double whole, double eps, int depth) {
    double p = (a + m) / 2, q = (m + b) / 2, fp = f(p), fq = f(q);
    double left = (m - a) / 6 * (fa + 4 * fp + fm), right = (b - m) / 6 * (fm + 4 * fq + fb);
    double change = left + right - whole;
    if (depth > 4 && (fabs(change) <= 15 * eps || depth > 45)) return left + right + change / 15;
    return refine(f, a, fa, p, fp, m, fm, left, eps / 2, depth + 1)
         + refine(f, m, fm, q, fq, b, fb, right, eps / 2, depth + 1);
}
template <class F>
double integrate(F f, double a, double b, double eps = 1e-9) {
    double m = (a + b) / 2, fa = f(a), fm = f(m), fb = f(b);
    return refine(f, a, fa, m, fm, b, fb, (b - a) / 6 * (fa + 4 * fm + fb), eps, 0);
}
// [endregion]
// [region pipes]
// volume common to two round bars with radii r <= R that cross at a right angle
double crossing(double r, double R) {
    auto slice = [&](double x) {                      // the cut at distance x is a rectangle
        return 4 * sqrt(max(0.0, r * r - x * x)) * sqrt(max(0.0, R * R - x * x));
    };
    return 2 * integrate(slice, 0, r);
}
// [endregion]
int main() {
    int degree;
    double a, b, r, R;
    cin >> degree;
    vector<double> c(degree + 1);
    for (double& x : c) cin >> x;
    cin >> a >> b >> r >> R;
    auto poly = [&](double x) {
        double y = 0;
        for (int i = degree; i >= 0; --i) y = y * x + c[i];
        return y;
    };
    cout << fixed << setprecision(9) << (degree <= 3 ? simpson(poly, a, b, 1) : simpson(poly, a, b, 500)) << " "
         << integrate(poly, a, b) << " " << crossing(min(r, R), max(r, R)) << "\n";
}
