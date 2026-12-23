#include <iostream>
#include <string>
#include "strings.hpp"

int main() {
    std::string p = "abab";
    auto go = build_automaton(p);
    std::cout << "| state k | matched so far | read a | read b | read any other letter |\n|---|---|---|---|---|\n";
    for (int k = 0; k <= 4; ++k)
        std::cout << "| " << k << " | " << (k ? p.substr(0, k) : "(nothing)") << " | " << go[k][0]
                  << " | " << go[k][1] << " | " << go[k][2] << " |\n";
}
