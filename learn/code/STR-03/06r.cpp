#include <iostream>
#include <string>
#include "str3.hpp"
int main() {
    std::string s;
    std::cin >> s;
    std::cout << min_rotation(s) << " " << canonical(s) << "\n";
}
