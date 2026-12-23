// Task 03: free walking circles.
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Site {
    double x, y, r, w;
};

template <class Function>
double smallest(double low, double high, Function f) {
    for (int round = 0; round < 80; ++round) {
        double third = (high - low) / 3;
        if (f(low + third) < f(high - third))
            high -= third;
        else
            low += third;
    }
    return f((low + high) / 2);
}

int main() {
    int n;
    std::cin >> n;
    std::vector<Site> s(n);
    for (Site& p : s) std::cin >> p.x >> p.y >> p.r >> p.w;
    auto cost = [&](double x, double y) {
        double total = 0;
        for (const Site& p : s) total += p.w * std::max(0.0, std::hypot(x - p.x, y - p.y) - p.r);
        return total;
    };
    auto column = [&](double x) {
        return smallest(-1000, 1000, [&](double y) { return cost(x, y); });
    };
    std::cout << std::fixed << std::setprecision(9) << smallest(-1000, 1000, column) << '\n';
}
