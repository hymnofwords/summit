// rows cols q, the grid, then "1 r c v" (set) or "2 r1 r2 c1 c2" (minimum of the rectangle).
#include <iostream>
#include "grid.hpp"

// [region main]
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    MinGrid grid(n, m);
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < m; ++c) {
            int v;
            std::cin >> v;
            grid.set(r, c, v);
        }
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int r, c, v;
            std::cin >> r >> c >> v;
            grid.set(r, c, v);
        } else {
            int r1, r2, c1, c2;
            std::cin >> r1 >> r2 >> c1 >> c2;
            std::cout << grid.query(r1, r2, c1, c2) << '\n';
        }
    }
}
// [endregion]
