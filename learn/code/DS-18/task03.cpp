#include <iostream>
#include <vector>
#include "ett.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    EulerForest f(n);
    std::vector<long long> water(n + 1, 0);
    for (int v = 1; v <= n; ++v) {
        std::cin >> water[v];
        f.set_value(v, static_cast<int>(water[v]));
    }
    while (q--) {
        int type, u, v;
        std::cin >> type >> u;
        if (type == 3) {
            std::cin >> v;
            water[u] += v;
            f.set_value(u, static_cast<int>(water[u]));
        } else if (type == 4) {
            std::cout << f.component(u).second << '\n';
        } else {
            std::cin >> v;
            if (type == 1) f.link(u, v);
            else f.cut(u, v);
        }
    }
}
