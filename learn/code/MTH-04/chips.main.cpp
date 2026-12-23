#include <iostream>
#include "chips.hpp"
int main() {
    int k;
    std::cin >> k;
    Result r = fire(k);
    std::cout << r.moves << ' ' << r.left << ' ' << r.right << ' ' << r.squares << '\n';
}
