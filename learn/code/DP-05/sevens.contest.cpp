#include <iostream>
#include "sevens.hpp"
int main() {
    long long n; int k;
    std::cin >> n >> k;
    std::cout << count_sevens(n, k) << '\n';
}
