#include <iostream>
#include <string>
int main() {
    std::string s;
    std::cin >> s;
    std::size_t at = 0;
    std::string best = s;
    for (std::size_t i = 1; i < s.size(); ++i) {
        std::string t = s.substr(i) + s.substr(0, i);
        if (t < best) {
            best = t;
            at = i;
        }
    }
    std::cout << at << " " << best << "\n";
}
