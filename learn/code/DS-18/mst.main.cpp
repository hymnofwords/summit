#include <iostream>
#include "mst.hpp"
// Input: n m, then m lines "u v w". After each: total, groups, bottleneck between 1 and n.
int main() {
    int n, m;
    std::cin >> n >> m;
    GrowingForest g(n, m);
    while (m--) {
        int u, v, w, worst;
        std::cin >> u >> v >> w;
        g.add(u, v, w);
        std::cout << g.total << ' ' << g.groups << ' ';
        if (n > 1 && g.bottleneck(1, n, worst)) std::cout << worst << '\n';
        else std::cout << "none\n";
    }
}
