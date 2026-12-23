#include <iostream>
#include "products.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> row(n), col(m);
    for (int& x : row) std::cin >> x;
    for (int& x : col) std::cin >> x;
    std::vector<std::vector<int>> t;
    if (!fill_table(row, col, t)) { std::cout << 0 << '\n'; return 0; }
    bool good = true;
    for (int i = 0; i < n; ++i) { int p = 1; for (int x : t[i]) p *= x; good &= p == row[i]; }
    for (int j = 0; j < m; ++j) { int p = 1; for (int i = 0; i < n; ++i) p *= t[i][j]; good &= p == col[j]; }
    // How many tables there are: every cell outside the last row and column is free.
    if (good) std::cout << (1LL << ((n - 1) * (m - 1))) << '\n';
    else std::cout << "BROKEN\n";
}
