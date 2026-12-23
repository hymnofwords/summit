#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int degree;
    cin >> degree;
    vector<long double> c(degree + 1);
    for (auto& x : c) cin >> x;
    long double a, b, r, R, exact = 0;
    cin >> a >> b >> r >> R;
    if (r > R) swap(r, R);
    for (int i = 0; i <= degree; ++i) exact += c[i] * (powl(b, i + 1) - powl(a, i + 1)) / (i + 1);
    const int parts = 100000;                         // midpoints after the change x = r sin t
    long double volume = 0, h = acosl(-1.0L) / 2 / parts;
    for (int i = 0; i < parts; ++i) {
        long double t = (i + 0.5L) * h;
        volume += 8 * r * r * cosl(t) * cosl(t) * sqrtl(R * R - r * r * sinl(t) * sinl(t)) * h;
    }
    cout << fixed << setprecision(9) << exact << " " << exact << " " << volume << "\n";
}
