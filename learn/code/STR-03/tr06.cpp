#include <iostream>
#include <string>
#include "str3.hpp"
int main() {
    const std::string s = "cabab";
    const int n = static_cast<int>(s.size());
    int i = 0, j = 1, k = 0;
    std::cout << "| i | j | k | Letter from i | Letter from j | Action |\n|---|---|---|---|---|---|\n";
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        std::cout << "| " << i << " | " << j << " | " << k << " | " << a << " | " << b << " | ";
        if (a == b) {
            ++k;
            std::cout << "tie, k grows |\n";
            continue;
        }
        bool first = a > b;
        int from = first ? i : j;
        if (first) i += k + 1;
        else j += k + 1;
        std::cout << "starts " << from;
        if (k > 0) std::cout << " to " << from + k;
        std::cout << " lose";
        if (k == 0) std::cout << "s";
        if (i == j) {
            ++j;
            std::cout << "; j moves off i";
        }
        std::cout << " |\n";
        k = 0;
    }
    std::cout << "\nThe loop stops with i = " << i << ", j = " << j << ". The answer is " << std::min(i, j) << ".\n";
}
