#include <iostream>
#include "walls.hpp"
int main() {
    int a, b, t;
    std::cin >> a >> b >> t;
    std::cout << lead_at_least(Binom(a + b), a, b, t) << '\n';
}
