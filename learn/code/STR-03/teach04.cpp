#include <iostream>
#include "str3.hpp"

int main() {
    PalHash fixed("racecars", 131);                 // a fixed base so the output is repeatable
    std::cout << fixed.is_palindrome(0, 7) << fixed.is_palindrome(0, 8) << "\n";
    EditablePal page("racecars", 131);
    std::cout << page.is_palindrome(0, 7);
    page.set(1, 'o');                               // rocecar
    std::cout << page.is_palindrome(0, 7);
    page.set(5, 'o');                               // rocecor
    std::cout << page.is_palindrome(0, 7) << "\n";
}
