// The smallest enclosing ball in any number of dimensions, to about 1 %.
// Input: n d, then n lines of d numbers. Output: the radius found.
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using Point = std::vector<double>;

double distance(const Point& a, const Point& b) {
    double s = 0;
    for (std::size_t i = 0; i < a.size(); ++i) s += (a[i] - b[i]) * (a[i] - b[i]);
    return std::sqrt(s);
}

int main() {
    int n, d;
    std::cin >> n >> d;
    std::vector<Point> points(n, Point(d));
    for (Point& p : points)
        for (double& v : p) std::cin >> v;

    // [region walk]
    Point centre = points[0];
    double best = 1e300;
    for (int k = 1; k <= 20000; ++k) {
        std::size_t far = 0;
        for (std::size_t i = 1; i < points.size(); ++i)
            if (distance(centre, points[i]) > distance(centre, points[far])) far = i;
        best = std::min(best, distance(centre, points[far]));   // every centre gives a real circle
        for (int j = 0; j < d; ++j) centre[j] += (points[far][j] - centre[j]) / (k + 1);
    }
    // [endregion]
    std::cout << std::fixed << std::setprecision(9) << best << '\n';
}
