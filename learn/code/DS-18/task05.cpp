#include <iostream>
#include "mst.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    GrowingForest g(n, q);
    while (q--) {
        int type, u, v;
        std::cin >> type >> u >> v;
        if (type == 1) {
            int w;
            std::cin >> w;
            g.add(u, v, w);
            std::cout << g.total << '\n';
        } else {
            int worst = 0;
            if (u == v) std::cout << 0 << '\n';
            else std::cout << (g.bottleneck(u, v, worst) ? worst : -1) << '\n';
        }
    }
}
