// Task 01: the hall inside the fenced field.
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Site {
    double x, y, w;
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
    double x1, y1, x2, y2;
    std::cin >> n >> x1 >> y1 >> x2 >> y2;
    std::vector<Site> s(n);
    for (Site& p : s) std::cin >> p.x >> p.y >> p.w;
    auto cost = [&](double x, double y) {
        double total = 0;
        for (const Site& p : s) total += p.w * std::hypot(x - p.x, y - p.y);
        return total;
    };
    auto column = [&](double x) {
        return smallest(y1, y2, [&](double y) { return cost(x, y); });
    };
    std::cout << std::fixed << std::setprecision(9) << smallest(x1, x2, column) << '\n';
}
