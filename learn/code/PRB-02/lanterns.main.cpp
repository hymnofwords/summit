#include <cstdio>
#include <iostream>
#include "lanterns.hpp"
// Input: n, then n percentages. Output: the expected number of blocks.
int main() {
    int n;
    std::cin >> n;
    std::vector<double> p(n);
    for (double& x : p) {
        std::cin >> x;
        x /= 100;
    }
    std::printf("%.9f\n", expected_blocks(p));
}
