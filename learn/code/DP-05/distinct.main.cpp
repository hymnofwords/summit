#include <iostream>
#include "distinct.hpp"
int main() {
    long long n;
    std::cin >> n;
    std::cout << Distinct(n).go(0, 0, true) << '\n';
}
