#include <cstdio>
#include <iostream>
#include "streak.hpp"
// Input: k and the percentage chance of heads.
int main() {
    int k, percent;
    std::cin >> k >> percent;
    std::printf("%.9f\n", flips_for_streak(k, percent / 100.0));
}
