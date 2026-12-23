#include <iostream>
#include "polya.hpp"
// Input: n flips. Output: orbit counts for 0..n black beads.
int main() {
    int n, flips;
    std::cin >> n >> flips;
    for (long long v : inventory(turns_and_flips(n, flips != 0), n)) std::cout << v << ' ';
    std::cout << '\n';
}
