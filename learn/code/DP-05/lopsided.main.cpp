#include <iostream>
#include "lopsided.hpp"
int main() {
    long long n;
    std::cin >> n;
    std::cout << Lopsided(n).count() << '\n';
}
