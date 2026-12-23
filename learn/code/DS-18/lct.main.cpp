#include <iostream>
#include "lct.hpp"
// Input: n q, n values, then "1 u v" link, "2 u v" cut, "3 u v" path sum and max, "4 u x" set value.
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
        if (type == 1) std::cout << f.link(u, v) << '\n';
        else if (type == 2) std::cout << f.cut(u, v) << '\n';
        else if (type == 4) f.set_value(u, v);
        else if (int top = f.path(u, v)) std::cout << f.t[top].sum << ' ' << f.t[f.t[top].best].value << '\n';
        else std::cout << "apart\n";
    }
}
