#include <iostream>
#include "polya.hpp"
int main() {
    int n, r;
    std::cin >> n >> r;
    std::cout << inventory(turns_and_flips(n, true), n)[r] << '\n';
}
