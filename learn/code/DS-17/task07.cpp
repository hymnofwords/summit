#include <iostream>
#include "kinetic.hpp"
// "1 t": day t. "2 i h a": tree i now stands h tall and grows a per day. "3 l r": tallest.
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<KineticMax::Line> lines(n);
    for (auto& s : lines) std::cin >> s.b >> s.a;
    KineticMax tree(lines);
    while (q--) {
        int op;
        std::cin >> op;
        if (op == 1) {
            long long day;
            std::cin >> day;
            tree.advance(day);
        } else if (op == 2) {
            int i;
            long long h, a;
            std::cin >> i >> h >> a;
            tree.set(i - 1, {a, h - a * tree.now});
        } else {
            int l, r;
            std::cin >> l >> r;
            std::cout << tree.max(l - 1, r - 1) << '\n';
        }
    }
}
