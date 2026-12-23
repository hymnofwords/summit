#include <iostream>
#include <string>
int main() {
    int n, q;
    std::string s;
    std::cin >> n >> q >> s;
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        if (type == 1) { s[x] = s[x] == '1' ? '0' : '1'; continue; }
        auto at = s.find(std::string(x, '1'));
        std::cout << (at == std::string::npos ? -1 : static_cast<int>(at)) << '\n';
    }
}
