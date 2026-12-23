#include <cmath>
#include <iostream>
#include "chernoff.hpp"
int main() {
    int percent, t;
    std::cin >> percent >> t;
    // The small factor keeps an exact tie, such as 10% against 1/10, on the allowed side.
    std::cout << runs_needed(percent / 100.0, std::pow(10.0, -t) * (1 + 1e-9)) << '\n';
}
