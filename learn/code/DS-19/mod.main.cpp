#include <iostream>
#include "modtree.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::int64_t> v(static_cast<std::size_t>(n));
    for (auto& x : v) std::cin >> x;
    ModTree tree(v);
    while (q--) {
        int type, a;
        std::int64_t b;
        std::cin >> type >> a >> b;
        if (type == 2) { tree.set(a, b); continue; }
        if (type == 1) { std::int64_t m; std::cin >> m; tree.mod(a, int(b), m); }
        else std::cout << tree.query(a, int(b)) << '\n';
    }
}
