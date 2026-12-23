#include <algorithm>
#include <iostream>
#include <vector>
#include "closest.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<Point> p(n);
    for (Point& q : p) std::cin >> q.x >> q.y;
    std::mt19937_64 rng(std::random_device{}());
    std::cout << closest_pair(p, rng) << '\n';
}
