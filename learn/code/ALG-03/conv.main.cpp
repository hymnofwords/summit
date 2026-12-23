#include <iostream>
#include "conv.hpp"
// Input: n, then a and b of length 2^n. Output: OR, AND, XOR and subset convolutions.
int main() {
    int n;
    std::cin >> n;
    Table a(std::size_t{1} << n), b = a;
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    for (const Table& c : {or_convolution(a, b), and_convolution(a, b), xor_convolution(a, b), subset_convolution(a, b)}) {
        for (auto x : c) std::cout << x << ' ';
        std::cout << '\n';
    }
}
