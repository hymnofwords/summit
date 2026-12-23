#include <cstdlib>
#include <iostream>
#include <random>
#include <utility>
#include <vector>
int main(int, char** argv) {
    std::mt19937 rng(std::atoi(argv[1]));
    int n = 1 + rng() % 12;
    std::vector<std::pair<int, int>> e;
    for (int v = 2; v <= n; ++v) e.push_back({1 + static_cast<int>(rng() % (v - 1)), v});
    int extra = n > 1 ? rng() % 8 : 0;
    for (int i = 0; i < extra; ++i) {
        int a = 1 + rng() % n, b = 1 + (a - 1 + 1 + rng() % (n - 1)) % n;
        e.push_back({a, b});
    }
    std::cout << n << ' ' << e.size() << '\n';
    for (auto [a, b] : e) std::cout << a << ' ' << b << '\n';
}
