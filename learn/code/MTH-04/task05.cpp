#include <iostream>
#include "spread.hpp"
int main() {
    long long n;
    int q;
    std::cin >> n >> q;
    while (q--) {
        long long k;
        std::cin >> k;
        std::cout << spread_at(n, k) << '\n';
    }
}
