// Prints the midpoint table for SRC-03.03. Sums are computed in long long so that the program itself never overflows.
#include <iostream>
#include <climits>
int main() {
    std::cout << "| lo | hi | (lo + hi) / 2 | lo + (hi − lo) / 2 | Same? |\n|---:|---:|---:|---:|---|\n";
    long long pairs[][2] = {{0, 9}, {2, 3}, {-3, -2}, {-8, -1}, {-1, 0}, {1500000000, 2000000000}};
    for (auto& p : pairs) {
        long long lo = p[0], hi = p[1];
        long long sum = lo + hi;
        long long a = sum / 2;                     // C++ division rounds towards zero
        long long b = lo + (hi - lo) / 2;          // hi - lo >= 0, so this rounds down
        std::cout << "| " << lo << " | " << hi << " | ";
        if (sum > INT_MAX) std::cout << "overflows `int` (lo + hi = " << sum << ")";
        else std::cout << a;
        std::cout << " | " << b << " | " << (sum > INT_MAX ? "no" : (a == b ? "yes" : "no")) << " |\n";
    }
}
