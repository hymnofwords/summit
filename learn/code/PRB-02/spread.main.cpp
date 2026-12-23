#include <iostream>
#include "spread.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (long long& x : a) std::cin >> x;
    std::cout << sum_spread(a) << '\n';
}
