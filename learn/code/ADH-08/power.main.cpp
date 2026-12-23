#include <iostream>
#include "power.hpp"
int main() {
    int n;
    long long k;
    std::cin >> n >> k;
    std::vector<int> p(n);
    for (int& x : p) { std::cin >> x; --x; }
    for (int x : power(p, k)) std::cout << x + 1 << ' ';
    std::cout << '\n';
}
