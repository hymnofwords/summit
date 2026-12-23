// The smallest circle holding all points, as "minimise the largest distance".
// Input: n, then n lines "x y w" (w is not used). Output: the radius.
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Point {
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
    std::cin >> n;
    std::vector<Point> p(n);
    for (Point& q : p) std::cin >> q.x >> q.y >> q.w;
    double low = -1000, high = 1000;
    // [region radius]
    // The largest of several distances is convex, so two nested searches still work.
    double radius = smallest(low, high, [&](double x) {
        return smallest(low, high, [&](double y) {
            double farthest = 0;
            for (const Point& q : p) farthest = std::max(farthest, std::hypot(x - q.x, y - q.y));
            return farthest;
        });
    });
    // [endregion]
    std::cout << std::fixed << std::setprecision(9) << radius << '\n';
}
