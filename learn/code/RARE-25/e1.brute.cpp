#include <iomanip>
#include <iostream>
#include <vector>
#include "ellipsoid.hpp"

int main() {
    int n;
    double k;
    std::cin >> n >> k;
    std::vector<double> x(n), y(n), w(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i] >> w[i];
    auto f = [&](double px, double py) {
        double value = k * std::fabs(py), gx = 0, gy = py > 0 ? k : py < 0 ? -k : 0;
        for (int i = 0; i < n; ++i) {
            double dx = px - x[i], dy = py - y[i], d = std::hypot(dx, dy);
            value += w[i] * d;
            if (d != 0) gx += w[i] * dx / d, gy += w[i] * dy / d;
        }
        return Cut{value, gx, gy};
    };
    // Kinks (sites and the road) are checked directly, because the referee cuts badly on them.
    double best = ellipsoid_min(f, 0, 0, 3000);
    for (int i = 0; i < n; ++i) best = std::min(best, f(x[i], y[i]).value);
    double low = -1000, high = 1000;
    for (int round = 0; round < 200; ++round) {
        double third = (high - low) / 3;
        if (f(low + third, 0).value < f(high - third, 0).value) high -= third;
        else low += third;
    }
    best = std::min(best, f(low, 0).value);
    std::cout << std::fixed << std::setprecision(9) << best << '\n';
}
