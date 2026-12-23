#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<int>> g(n, std::vector<int>(m));
    for (auto& row : g) for (int& v : row) std::cin >> v;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) { int r, c; std::cin >> r >> c; std::cin >> g[r][c]; continue; }
        int r1, r2, c1, c2, best = INT_MAX;
        std::cin >> r1 >> r2 >> c1 >> c2;
        for (int r = r1; r <= r2; ++r) for (int c = c1; c <= c2; ++c) best = std::min(best, g[r][c]);
        std::cout << best << '\n';
    }
}
