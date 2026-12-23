#include <cstdio>
#include <iostream>
#include "cycles.hpp"
int main() {
    int n, lo, hi;
    std::cin >> n >> lo >> hi;
    std::printf("%.9f\n", expected_cycles(n, lo, hi));
}
