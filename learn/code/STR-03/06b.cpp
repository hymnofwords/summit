#include <algorithm>
#include <iostream>
#include <string>
int main() {
    std::string a, b;
    std::cin >> a >> b;
    bool same = false;
    for (int flip = 0; flip < 2; ++flip) {
        for (std::size_t i = 0; i < a.size(); ++i) same = same || a.substr(i) + a.substr(0, i) == b;
        std::reverse(a.begin(), a.end());
    }
    std::cout << (same ? "SAME" : "DIFFERENT") << "\n";
}
