#include <chrono>
#include <iostream>
#include "freivalds.hpp"
int main() {
    int n;
    std::cin >> n;
    Matrix a(n, std::vector<long long>(n)), b = a, c = a;
    for (Matrix* m : {&a, &b, &c})
        for (auto& row : *m)
            for (long long& v : row) std::cin >> v;
    std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    std::cout << (product_looks_right(a, b, c, 2, rng) ? "YES" : "NO") << '\n';
}
