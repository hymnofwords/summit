#include <iostream>
#include "split.hpp"
int main() {
    long long s, k;
    std::cin >> s >> k;
    std::cout << best_product(s, k) << '\n';
}
