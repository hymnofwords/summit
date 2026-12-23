// n points, then q rectangles x1 x2 y1 y2 with inclusive sides; print how many points each holds.
#include <iostream>
#include "dom.hpp"

// [region main]
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<Point> points(n);
    for (Point& p : points) std::cin >> p.x >> p.y;
    std::vector<Point> corners;
    for (int i = 0; i < q; ++i) {
        int x1, x2, y1, y2;
        std::cin >> x1 >> x2 >> y1 >> y2;
        corners.push_back({x2, y2});
        corners.push_back({x1 - 1, y2});
        corners.push_back({x2, y1 - 1});
        corners.push_back({x1 - 1, y1 - 1});
    }
    std::vector<long long> c = countCorners(points, corners);
    for (int i = 0; i < 4 * q; i += 4)
        std::cout << c[i] - c[i + 1] - c[i + 2] + c[i + 3] << '\n';
}
// [endregion]
