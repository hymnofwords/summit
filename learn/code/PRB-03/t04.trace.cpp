#include <cmath>
#include <cstdio>
#include <initializer_list>
#include "birthday.hpp"
int main() {
    std::printf("| People k | Pairs | Expected equal pairs k(k-1)/730 | Chance all 365-day birthdays differ |\n|---:|---:|---:|---:|\n");
    for (int k : {5, 10, 20, 22, 23, 30, 50, 70})
        std::printf("| %d | %d | %.3f | %.4f |\n", k, k * (k - 1) / 2, k * (k - 1) / 730.0, all_different(k, 365));
    std::printf("\n| Number of boxes d | First k with an even chance of a shared box | 1.1774 sqrt(d) |\n|---:|---:|---:|\n");
    for (long long d : {365LL, 1000000LL, 1000000007LL, 1LL << 32})
        std::printf("| %lld | %lld | %.0f |\n", d, half_way(d), 1.1774 * std::sqrt(static_cast<double>(d)));
    std::printf("\n| Keys n | Width | Chance that some two fingerprints agree, at most n(n-1)/(2d) |\n|---:|---|---:|\n");
    double n = 200000;
    std::printf("| 200000 | 10^9 + 7 | %.2f (a bound above 1 says nothing) |\n", n * (n - 1) / 2 / 1000000007.0);
    std::printf("| 200000 | 2^61 | %.1e |\n| 200000 | 2^64 | %.1e |\n", n * (n - 1) / 2 / std::pow(2.0, 61), n * (n - 1) / 2 / std::pow(2.0, 64));
}
