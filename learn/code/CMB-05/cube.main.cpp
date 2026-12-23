#include <iostream>
#include "polya.hpp"
int main() {
    long long k;
    std::cin >> k;
    std::cout << colour_count(cube_rotations(), k) << '\n';
}
