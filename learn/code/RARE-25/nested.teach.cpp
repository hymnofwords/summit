// The cheapest meeting point by one ternary search inside another.
// Input: n, then n lines "x y w". Output: the smallest total weighted distance.
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct House {
    double x, y, w;
};

double cost(const std::vector<House>& houses, double x, double y) {
    double total = 0;
    for (const House& h : houses) total += h.w * std::hypot(x - h.x, y - h.y);
    return total;
}

// [region nested]
// Smallest value of a convex function of one variable on [low, high].
template <class Function>
double smallest(double low, double high, Function f) {
    for (int round = 0; round < 80; ++round) {      // the width shrinks by 2/3 each round
        double third = (high - low) / 3;
        double left = low + third, right = high - third;
        if (f(left) < f(right))
            high = right;                           // the bottom is not right of `right`
        else
            low = left;                             // the bottom is not left of `left`
    }
    return f((low + high) / 2);
}

double best_total(const std::vector<House>& houses) {
    double min_x = houses[0].x, max_x = houses[0].x;
    double min_y = houses[0].y, max_y = houses[0].y;
    for (const House& h : houses) {
        min_x = std::min(min_x, h.x);
        max_x = std::max(max_x, h.x);
        min_y = std::min(min_y, h.y);
        max_y = std::max(max_y, h.y);
    }
    // Outer search over x. The value of one x is itself the answer of a search over y.
    return smallest(min_x, max_x, [&](double x) {
        return smallest(min_y, max_y, [&](double y) { return cost(houses, x, y); });
    });
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<House> houses(n);
    for (House& h : houses) std::cin >> h.x >> h.y >> h.w;
    std::cout << std::fixed << std::setprecision(9) << best_total(houses) << '\n';
}
