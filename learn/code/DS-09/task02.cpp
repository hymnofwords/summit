#include <iostream>
#include "assign_add.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    AssignAddTree t(a);
    while (q--) {
        int type, l, r;
        long long x = 0;
        std::cin >> type >> l >> r;
        if (type <= 2) std::cin >> x;
        if (type == 1) t.assign(l, r, x);
        else if (type == 2) t.add(l, r, x);
        else std::cout << t.sum(l, r) << ' ' << t.minimum(l, r) << '\n';
    }
}
