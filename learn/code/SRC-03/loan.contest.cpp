// Bisection on real numbers as a reusable function, contest version. Same input and output as loan.teach.cpp.
#include <bits/stdc++.h>
using namespace std;

// [region snippet]
// The boundary between "no" and "yes" on [lo, hi], where ok(lo) is false and ok(hi) is true.
// 100 rounds always end and are enough for any range of doubles. Returns the "yes" side.
// Usage: double d = firstTrueReal(0, v * (1 + r), [&](double x) { return debtLeft(v, r, m, x) <= 0; });
template <class F> double firstTrueReal(double lo, double hi, F ok) {
    for (int round = 0; round < 100; round++) {
        double mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid; else lo = mid;
    }
    return hi;
}
// [endregion]

double debtLeft(double v, double r, int m, double d) {
    double debt = v;
    for (int k = 0; k < m; k++) debt = debt * (1 + r) - d;
    return debt;
}

int main() {
    int t; cin >> t;
    cout << fixed << setprecision(6);
    while (t--) {
        double v, p; int m; cin >> v >> p >> m;
        double r = p / 100;
        cout << firstTrueReal(0, v * (1 + r), [&](double x) { return debtLeft(v, r, m, x) <= 0; }) << '\n';
    }
}
