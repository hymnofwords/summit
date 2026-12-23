// The best centre is a buoy, the middle of two buoys, or the circumcentre of three.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<double, double>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    double best = 1e300;
    auto tryCentre = [&](double cx, double cy) {
        double far = 0;
        for (auto [x, y] : p) far = max(far, (x - cx) * (x - cx) + (y - cy) * (y - cy));
        best = min(best, far);
    };
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            tryCentre((p[i].first + p[j].first) / 2, (p[i].second + p[j].second) / 2);
            for (int k = j + 1; k < n; ++k) {
                const double ax = p[i].first, ay = p[i].second;
                const double bx = p[j].first - ax, by = p[j].second - ay, cx = p[k].first - ax, cy = p[k].second - ay;
                const double d = 2 * (bx * cy - by * cx);
                if (fabs(d) < 1e-9) continue;
                const double ux = (cy * (bx * bx + by * by) - by * (cx * cx + cy * cy)) / d;
                const double uy = (bx * (cx * cx + cy * cy) - cx * (bx * bx + by * by)) / d;
                tryCentre(ax + ux, ay + uy);
            }
        }
    cout << fixed << setprecision(9) << best << "\n";
}
