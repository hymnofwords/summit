#include <chrono>
#include <iostream>
#include "closest.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<Point> p(n);
    for (Point& q : p) std::cin >> q.x >> q.y;
    std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    std::cout << closest_pair(p, rng) << '\n';
}
