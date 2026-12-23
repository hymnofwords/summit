#include <algorithm>
#include <iostream>
#include <string>
#include "str3.hpp"

// Two bead bracelets: the same one, if turning or flipping is allowed?
std::string name_of(const std::string& s) {
    std::string back(s.rbegin(), s.rend());
    return std::min(canonical(s), canonical(back));
}

int main() {
    std::string a, b;
    std::cin >> a >> b;
    std::cout << (name_of(a) == name_of(b) ? "SAME" : "DIFFERENT") << "\n";
}
