#include <iostream>
#include <random>
#include <string>
#include "str3.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    int q;
    std::cin >> s >> q;
    std::mt19937_64 rng(std::random_device{}());
    EditablePal page(s, std::uniform_int_distribution<std::uint64_t>(256, MOD61 - 1)(rng));
    while (q-- > 0) {
        char kind;
        int a;
        std::cin >> kind >> a;
        if (kind == '=') {
            char ch;
            std::cin >> ch;
            page.set(a, ch);
        } else {
            int r;
            std::cin >> r;
            std::cout << (page.is_palindrome(a, r) ? "YES" : "NO") << "\n";
        }
    }
}
