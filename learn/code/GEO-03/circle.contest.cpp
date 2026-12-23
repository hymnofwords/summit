#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// number of common points and, if any, the sum of their coordinates (a check-friendly summary)
// circle centre (0, 0) radius r, line a x + b y = c
int lineCircle(double r, double a, double b, double c, vector<pair<double, double>>& out) {
    double n = a * a + b * b;
    double fx = a * c / n, fy = b * c / n;                       // foot of the perpendicular from the centre
    double h2 = r * r - c * c / n;                               // half chord squared
    if (h2 < -1e-9) return 0;
    if (h2 < 1e-9) { out = {{fx, fy}}; return 1; }
    double k = sqrt(h2 / n);
    out = {{fx - b * k, fy + a * k}, {fx + b * k, fy - a * k}};
    return 2;
}
// circle (0,0) r and circle (x, y) s: their common points lie on a line
int circleCircle(double r, double x, double y, double s, vector<pair<double, double>>& out) {
    if (x == 0 && y == 0) return r == s ? -1 : 0;                // -1: the same circle
    return lineCircle(r, 2 * x, 2 * y, r * r - s * s + x * x + y * y, out);
}
// [endregion]
int main() {
    double r, x, y, s;
    cin >> r >> x >> y >> s;
    vector<pair<double, double>> out;
    int k = circleCircle(r, x, y, s, out);
    cout << k << "\n";
    sort(out.begin(), out.end(), [](auto a, auto b) { return pair(llround(a.first * 1000), llround(a.second * 1000)) < pair(llround(b.first * 1000), llround(b.second * 1000)); });
    for (auto [px, py] : out) printf("%.3f %.3f\n", px + 0.0, py + 0.0);
}
