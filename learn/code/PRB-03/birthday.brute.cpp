#include <cmath>
#include <iostream>
int main() {
    long long d;
    std::cin >> d;
    long double logs = 0;  // add logarithms instead of multiplying
    long long k = 0;
    while (logs > std::log(0.5L) + 1e-15L) {
        if (k == d) { ++k; break; }
        logs += std::log1p(-static_cast<long double>(k) / d);
        ++k;
    }
    std::cout << k << '\n';
}
