#include <iostream>
#include "kinetic.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<KineticMax::Line> lines(n);
    for (auto& s : lines) std::cin >> s.a >> s.b;
    KineticMax tree(lines);
    while (q--) {
        int op;
        std::cin >> op;
        if (op == 1) {
            long long t;
            std::cin >> t;
            tree.advance(t);
        } else if (op == 2) {
            int i;
            long long a, b;
            std::cin >> i >> a >> b;
            tree.set(i, {a, b});
        } else {
            int l, r;
            std::cin >> l >> r;
            std::cout << tree.max(l, r) << '\n';
        }
    }
}
