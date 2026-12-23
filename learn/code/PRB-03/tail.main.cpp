#include <cstdio>
#include <iostream>
#include "chernoff.hpp"
int main() {
    int n, num, need;
    std::cin >> n >> num >> need;
    double p = num / 10.0, exact = binomial_tail(n, p, need), mean = n * p;
    bool bounded = need < mean || mean == 0 || exact <= chernoff_upper(mean, need / mean) + 1e-12;
    std::printf("%.9f %s\n", exact, bounded ? "bounded" : "BROKEN");
}
