#include <iostream>
#include "freivalds.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::mt19937_64 rng(std::random_device{}());
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        Matrix a(n, std::vector<long long>(n)), b = a, c = a;
        for (Matrix* m : {&a, &b, &c})
            for (auto& row : *m)
                for (long long& v : row) std::cin >> v;
        std::cout << (product_looks_right(a, b, c, 2, rng) ? "YES\n" : "NO\n");
    }
}
