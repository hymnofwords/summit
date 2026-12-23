#include <iostream>
#include "zeros.hpp"
int main() {
    long long n;
    std::cin >> n;
    std::cout << Zeros(n).count() << '\n';
}
