#include <iostream>
#include "letters.hpp"
int main() {
    std::array<int, 3> c{};
    std::cin >> c[0] >> c[1] >> c[2];
    std::string w = first_word(c);
    std::cout << (w.empty() ? "-1" : w) << '\n';
}
