// E1, the substation. Input: n k, then n lines "x y w". Output: the smallest total cost
// of weighted cables to the sites plus k per unit of trench to the road y = 0.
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
    double k;
    std::cin >> n >> k;
    std::vector<Site> sites(n);
    for (Site& s : sites) std::cin >> s.x >> s.y >> s.w;
    // [region cost]
    auto cost = [&](double x, double y) {
        double total = k * std::fabs(y);                 // the trench to the road
        for (const Site& s : sites) total += s.w * std::hypot(x - s.x, y - s.y);
        return total;
    };
    double answer = smallest(-1000, 1000, [&](double x) {
        return smallest(-1000, 1000, [&](double y) { return cost(x, y); });
    });
    // [endregion]
    std::cout << std::fixed << std::setprecision(9) << answer << '\n';
}
