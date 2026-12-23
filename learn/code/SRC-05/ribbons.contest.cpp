// Ribbon pieces, contest version: 60 rounds, long double.
#include <bits/stdc++.h>
using namespace std;

// [region snippet]
// Real-valued "largest x with ok(x)": ok true...true false...false. 60 halvings shrink a width of 10^7 to far below 10^-9.
template <class F> double largestReal(double lo, double hi, F ok) {
    for (int i = 0; i < 60; ++i) {
        double mid = (lo + hi) / 2;
        (ok(mid) ? lo : hi) = mid;
    }
    return lo;
}
// [endregion]

int main() {
    int n; double M;
    scanf("%d %lf", &n, &M);
    vector<double> a(n);
    for (auto& v : a) scanf("%lf", &v);
    double top = *max_element(a.begin(), a.end());
    auto ok = [&](double L) { double c = 0; for (double r : a) c += floor(r / L); return c >= M; };
    printf("%.9f\n", largestReal(0, top + 1, ok));
}
