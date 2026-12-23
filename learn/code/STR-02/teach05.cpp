#include <iostream>
#include <string>
#include "strings.hpp"

int main() {
    for (std::string s : {"abcabcabcab", "abcabcabc", "aaaa", "abcd"}) {
        std::cout << s << ": borders";
        for (int b : borders(s)) std::cout << ' ' << b;
        std::cout << "; periods";
        for (int b : borders(s)) std::cout << ' ' << s.size() - b;
        std::cout << ' ' << s.size() << "; whole block " << primitive_block(s) << '\n';
    }
}
