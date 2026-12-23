#include <iostream>
#include "lct.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    LinkCut f(n);
    for (int v = 1; v <= n; ++v) {
        int x;
        std::cin >> x;
        f.set_value(v, x);
    }
    while (q--) {
        int type, u, v;
        std::cin >> type >> u >> v;
        if (type == 1) f.link(u, v);
        else if (type == 2) f.cut(u, v);
        else if (type == 3) f.set_value(u, v);
        else {
            int top = f.path(u, v);
            std::cout << (top ? f.t[f.t[top].best].value : -1) << '\n';
        }
    }
}
