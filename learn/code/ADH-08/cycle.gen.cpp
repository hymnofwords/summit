#include <algorithm>
#include <iostream>
#include <vector>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    int n = r.get(3, 9);
    std::vector<std::pair<int, int>> all;
    for (int u = 1; u <= n; ++u)
        for (int v = u + 1; v <= n; ++v) all.push_back({u, v});
    int total = static_cast<int>(all.size());
    int top = 2;
    while (top * n + 1 <= total) ++top;   // largest k with (k-1)*n < total
    int k = r.get(2, std::max(2, top));
    if ((k - 1) * n + 1 > total) k = 2;
    int m = r.get((k - 1) * n + 1 > total ? total : (k - 1) * n + 1, total);
    std::shuffle(all.begin(), all.end(), r.g);
    if (m <= (k - 1) * n) { n = 4; std::cout << "4 6 2\n1 2\n1 3\n1 4\n2 3\n2 4\n3 4\n"; return 0; }
    std::cout << n << ' ' << m << ' ' << k << '\n';
    for (int i = 0; i < m; ++i) std::cout << all[i].first << ' ' << all[i].second << '\n';
}
