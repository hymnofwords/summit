#include <iostream>
#include <string>
#include "str3.hpp"

int main() {
    const std::string s = "abaaba";
    std::vector<int> p = manacher(s);
    for (int x : p) std::cout << x << " ";
    std::cout << "\n";
    long long count = 0;
    int longest = 0;
    for (int x : p) {
        count += (x + 1) / 2;                 // palindromes sharing this centre
        longest = std::max(longest, x);
    }
    std::cout << count << " " << longest << "\n";
    std::cout << is_palindrome(p, 2, 4) << is_palindrome(p, 1, 4) << "\n";   // "aa", "baa"
}
