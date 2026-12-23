#include <iostream>
#include <string>
#include "strings.hpp"

int main() {
    std::string pattern = "abab";
    std::string text = "abaababab";
    auto go = build_automaton(pattern);

    int state = 0;                                  // letters of the pattern matched
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        state = go[state][text[i] - 'a'];           // one table look-up per letter
        std::cout << text[i] << " -> state " << state;
        if (state == static_cast<int>(pattern.size())) std::cout << "  match ends here";
        std::cout << '\n';
    }
}
