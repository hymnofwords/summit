#include <iostream>
#include <string>
#include "str3.hpp"
// count, longest, and every substring test
int main() {
    std::string s;
    std::cin >> s;
    std::vector<int> p = manacher(s);
    long long count = 0;
    int longest = 0;
    for (int x : p) {
        count += (x + 1) / 2;
        longest = std::max(longest, x);
    }
    std::cout << count << " " << longest << "\n";
    const int n = static_cast<int>(s.size());
    for (int l = 0; l <= n; ++l)
        for (int r = l; r <= n; ++r) std::cout << is_palindrome(p, l, r);
    std::cout << "\n";
}
