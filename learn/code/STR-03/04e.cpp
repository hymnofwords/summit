#include <iostream>
#include <string>
#include "str3.hpp"
// edits ("= i c") and tests ("? l r")
int main() {
    std::string s;
    int q;
    std::cin >> s >> q;
    EditablePal page(s, 1000003);
    while (q-- > 0) {
        char kind;
        int a;
        std::cin >> kind >> a;
        if (kind == '=') {
            char c;
            std::cin >> c;
            page.set(a, c);
        } else {
            int r;
            std::cin >> r;
            std::cout << page.is_palindrome(a, r) << "\n";
        }
    }
}
