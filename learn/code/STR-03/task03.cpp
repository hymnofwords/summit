#include <iostream>
#include <string>
#include <vector>
#include "str3.hpp"

int main() {
    std::string s;
    std::cin >> s;
    const int n = static_cast<int>(s.size());
    std::vector<int> p = manacher(s), answer(n);
    int c = 2 * n;                                  // the furthest centre still possible
    for (int i = n - 1; i >= 0; --i) {
        while (c - p[c] > 2 * i) --c;               // its palindrome starts to the right of i
        answer[i] = c - 2 * i;
    }
    for (int i = 0; i < n; ++i) std::cout << answer[i] << " \n"[i == n - 1];
}
