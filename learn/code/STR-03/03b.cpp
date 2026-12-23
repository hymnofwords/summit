#include <algorithm>
#include <iostream>
#include <string>
int main() {
    std::string s;
    std::cin >> s;
    for (std::size_t l = 0; l < s.size(); ++l) {
        std::string t = s + std::string(s.rend() - static_cast<long>(l), s.rend());
        std::string u(t.rbegin(), t.rend());
        if (t == u) {
            std::cout << l << "\n";
            return 0;
        }
    }
}
