#include <cstdio>
#include <iostream>
#include "spreadvar.hpp"
int main() {
    int people, days;
    std::cin >> people >> days;
    auto [mean, var] = shared_pairs(people, days);
    std::printf("%.9f %.9f\n", mean, var);
}
