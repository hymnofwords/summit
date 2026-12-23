#include <iostream>
#include "hash.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    int q;
    std::cin >> s >> q;
    PrefixHash h(s);
    while (q--) {
        int a, la, b, lb;
        std::cin >> a >> la >> b >> lb;
        int order = compare_parts(s, h, a, la, b, lb);
        std::cout << (order < 0 ? '<' : order > 0 ? '>' : '=') << '\n';
    }
}
