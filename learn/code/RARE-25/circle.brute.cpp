// The smallest circle is fixed by one, two or three points: try them all.
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<double> x(n), y(n), w(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i] >> w[i];
    double best = 1e300;
    auto consider = [&](double cx, double cy) {
        double r = 0;
        for (int i = 0; i < n; ++i) r = std::max(r, std::hypot(cx - x[i], cy - y[i]));
        best = std::min(best, r);
    };
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            consider((x[i] + x[j]) / 2, (y[i] + y[j]) / 2);
            for (int k = j + 1; k < n; ++k) {
                double ax = x[j] - x[i], ay = y[j] - y[i], bx = x[k] - x[i], by = y[k] - y[i];
                double d = 2 * (ax * by - ay * bx);
                if (std::fabs(d) < 1e-9) continue;
                double a2 = ax * ax + ay * ay, b2 = bx * bx + by * by;
                consider(x[i] + (by * a2 - ay * b2) / d, y[i] + (ax * b2 - bx * a2) / d);
            }
        }
    std::cout << std::fixed << std::setprecision(9) << best << '\n';
}
