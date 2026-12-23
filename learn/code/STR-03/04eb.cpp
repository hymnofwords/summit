#include <algorithm>
#include <iostream>
#include <string>
int main() {
    std::string s;
    int q;
    std::cin >> s >> q;
    while (q-- > 0) {
        char kind;
        int a;
        std::cin >> kind >> a;
        if (kind == '=') std::cin >> s[a];
        else {
            int r;
            std::cin >> r;
            std::string x = s.substr(a, r - a), y(x.rbegin(), x.rend());
            std::cout << (x == y) << "\n";
        }
    }
}
