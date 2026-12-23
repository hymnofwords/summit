#include <iostream>
#include <vector>
#include "str3.hpp"

int main() {
    XorTrie numbers;
    for (int y : {3, 10, 5, 12}) numbers.add(y);
    std::cout << numbers.best(6) << "\n";              // the best partner for 6
    std::cout << numbers.count_below(6, 11) << "\n";   // partners with 6 ^ y < 11
    std::cout << max_block_xor({4, 1, 7, 2}) << "\n";
}
