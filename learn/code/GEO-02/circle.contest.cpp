#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// crossing points of two circles {x, y, r}; returns false if the circles are the same
bool circleCircle(array<ll, 3> a, array<ll, 3> b, vector<pair<double, double>>& out) {
    ll dx = b[0] - a[0], dy = b[1] - a[1], r = a[2], s = b[2];
    ll d2 = dx * dx + dy * dy;
    if (d2 == 0) return r != s;
    ll far = (r + s) * (r + s), near = (r - s) * (r - s);
    if (d2 > far || d2 < near) return true;                       // apart, or one inside the other: decided exactly
    double t = double(d2 + r * r - s * s) / (2.0 * double(d2));   // foot of the common chord, as a fraction of d
    double mx = a[0] + t * dx, my = a[1] + t * dy;
    if (d2 == far || d2 == near) {
        out = {{mx, my}};
        return true;
    }
    double h = sqrt(double(far - d2) * double(d2 - near)) / (2.0 * double(d2));   // half chord, divided by d
    out = {{mx - h * dy, my + h * dx}, {mx + h * dy, my - h * dx}};   // left of a->b first
    return true;
}
// [endregion]
int main() {
    array<ll, 3> a, b;
    for (auto& v : a) cin >> v;
    for (auto& v : b) cin >> v;
    vector<pair<double, double>> out;
    if (!circleCircle(a, b, out)) {
        cout << -1 << "\n";
        return 0;
    }
    cout << out.size() << "\n" << fixed << setprecision(9);
    for (auto& [x, y] : out) cout << x + 0.0 << " " << y + 0.0 << "\n";
}
