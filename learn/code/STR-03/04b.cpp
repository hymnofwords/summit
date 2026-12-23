#include <iostream>
#include <string>
int main() {
    std::string s;
    int q;
    std::cin >> s >> q;
    while (q-- > 0) {
        int l, r, bad = 0;
        std::cin >> l >> r;
        for (int i = l, j = r - 1; i < j; ++i, --j) bad += s[i] != s[j];
        std::cout << (bad <= 1 ? "YES" : "NO") << "\n";
    }
}
