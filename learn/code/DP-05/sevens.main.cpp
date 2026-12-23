#include <iostream>
#include "sevens.hpp"
int main() {
    long long n; int k;
    std::cin >> n >> k;
    std::cout << Sevens(n, k).count() << '\n';
}
