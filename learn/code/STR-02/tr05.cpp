#include <iostream>
#include <string>
#include "strings.hpp"

int main() {
    std::string s = "abaababaaba";
    std::cout << "| border length | border | period = 11 - length | first p letters |\n|---|---|---|---|\n";
    for (int b : borders(s))
        std::cout << "| " << b << " | " << s.substr(0, b) << " | " << s.size() - b << " | " << s.substr(0, s.size() - b) << " |\n";
}
