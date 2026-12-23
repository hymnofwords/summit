#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = static_cast<int>(r.get(1, 6)), k = static_cast<int>(r.get(1, 3)), m = static_cast<int>(r.get(1, 4));
    std::vector<int> a(n), b(n);
    for (auto& x : a) x = static_cast<int>(r.get(0, m - 1));
    b = a;
    for (int j = 0; j < 8; ++j) {  // legal moves, then sometimes spoil one cell
        int i = static_cast<int>(r.get(0, n - 1));
        if (i + k < n) b[i] = (b[i] + 1) % m, b[i + k] = (b[i + k] + 1) % m;
    }
    if (r.get(0, 1)) b[r.get(0, n - 1)] = static_cast<int>(r.get(0, m - 1));
    std::cout << n << ' ' << k << ' ' << m << '\n';
    for (int x : a) std::cout << x << ' ';
    std::cout << '\n';
    for (int x : b) std::cout << x << ' ';
    std::cout << '\n';
}
