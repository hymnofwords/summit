#include <iostream>
#include "ett.hpp"
// Input: n q, then "1 u v" link, "2 u v" cut, "3 u 0" component size and sum, "4 u x" set value,
// "5 v p" sum on v's side of edge p-v.
int main() {
    int n, q;
    std::cin >> n >> q;
    EulerForest f(n);
    while (q--) {
        int type, u, v;
        std::cin >> type >> u >> v;
        if (type == 1) std::cout << f.link(u, v) << '\n';
        else if (type == 2) std::cout << f.cut(u, v) << '\n';
        else if (type == 4) f.set_value(u, v);
        else if (type == 3) {
            auto [size, sum] = f.component(u);
            std::cout << size << ' ' << sum << '\n';
        } else if (f.arc.count({v, u})) std::cout << f.side_sum(u, v) << '\n';
        else std::cout << "no edge\n";
    }
}
