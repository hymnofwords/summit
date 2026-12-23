#include <iostream>
#include <string>
int main() {
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    while (q--) {
        int type, l, r;
        std::cin >> type >> l;
        if (type == 1) { char c; std::cin >> c; s[l] = c; continue; }
        std::cin >> r;
        std::string stack;
        int pairs = 0;
        for (int i = l; i <= r; ++i) {
            if (s[i] == '(') stack += '(';
            else if (!stack.empty()) { stack.pop_back(); ++pairs; }
        }
        std::cout << pairs << '\n';
    }
}
