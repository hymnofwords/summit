#include <algorithm>
#include <iostream>
#include "intersect.hpp"
#include "oracles.hpp"

// Jars: n, then n lines "shelf code".
int main() {
    int n;
    std::cin >> n;
    std::vector<int> shelf(n);
    std::vector<unsigned> code(n);
    int shelves = 0;
    for (int i = 0; i < n; ++i) {
        std::cin >> shelf[i] >> code[i];
        shelves = std::max(shelves, shelf[i] + 1);
    }
    std::vector<int> cap(shelves, 1);
    std::vector<char> in = intersect(n, xor_rule(code), colour_rule(shelf, cap));
    int size = 0;
    for (char c : in) size += c;
    std::cout << size << '\n';
}
