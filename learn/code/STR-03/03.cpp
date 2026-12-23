#include <iostream>
#include <string>
#include "str3.hpp"

// Fewest letters to append to s so that the whole string reads the same both ways.
int main() {
    std::string s;
    std::cin >> s;
    const int n = static_cast<int>(s.size());
    std::vector<int> p = manacher(s);
    for (int l = 0; l < n; ++l) {
        if (is_palindrome(p, l, n)) {     // the first such l gives the longest palindromic ending
            std::cout << l << "\n";
            return 0;
        }
    }
}
