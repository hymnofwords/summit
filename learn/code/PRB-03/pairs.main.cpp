#include <iostream>
#include "safehash.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (long long& v : a) std::cin >> v;
    std::cout << equal_pairs(a) << '\n';
}
