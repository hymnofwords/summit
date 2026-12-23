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
        int l, r, k;
        std::cin >> l >> r >> k;
        int len = r - l - k;
        std::cout << (h.get(l, len) == h.get(l + k, len) ? "YES" : "NO") << '\n';
    }
}
