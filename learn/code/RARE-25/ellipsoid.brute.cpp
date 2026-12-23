#include <iomanip>
#include <iostream>
#include <vector>
#include "ellipsoid.hpp"

int main() {
    int n;
    std::cin >> n;
    std::vector<double> x(n), y(n), w(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i] >> w[i];
    auto f = [&](double px, double py) {
        double value = 0, gx = 0, gy = 0, held = 0;
        for (int i = 0; i < n; ++i) {
            double dx = px - x[i], dy = py - y[i], d = std::hypot(dx, dy);
            value += w[i] * d;
            if (d == 0) held += w[i];
            else gx += w[i] * dx / d, gy += w[i] * dy / d;
        }
        double len = std::hypot(gx, gy), keep = len > held ? (len - held) / len : 0;
        return Cut{value, gx * keep, gy * keep};
    };
    double best = ellipsoid_min(f, 0, 0, 3000);
    for (int i = 0; i < n; ++i) best = std::min(best, f(x[i], y[i]).value);   // the kinks, checked directly
    std::cout << std::fixed << std::setprecision(9) << best << '\n';
}
