// Different method: the closed form 1/p + 1/p^2 + ... + 1/p^k.
#include <cstdio>
#include <iostream>
int main() {
    int k, percent;
    std::cin >> k >> percent;
    double total = 0, term = 1;
    for (int i = 0; i < k; ++i) {
        term *= 100.0 / percent;
        total += term;
    }
    std::printf("%.9f\n", total);
}
