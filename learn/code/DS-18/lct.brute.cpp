#include <algorithm>
#include <iostream>
#include "forest.brute.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> val(n + 1);
    for (int v = 1; v <= n; ++v) std::cin >> val[v];
    PlainForest f(n);
    while (q--) {
        int type, u, v;
        std::cin >> type >> u >> v;
        if (type == 1) std::cout << f.link(u, v) << '\n';
        else if (type == 2) std::cout << f.cut(u, v) << '\n';
        else if (type == 4) val[u] = v;
        else {
            std::vector<int> p = f.path(u, v);
            if (p.empty()) { std::cout << "apart\n"; continue; }
            long long sum = 0;
            int top = val[p[0]];
            for (int x : p) { sum += val[x]; top = std::max(top, val[x]); }
            std::cout << sum << ' ' << top << '\n';
        }
    }
}
