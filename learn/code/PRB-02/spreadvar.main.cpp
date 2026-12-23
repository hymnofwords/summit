#include <cstdio>
#include <iostream>
#include "spreadvar.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<double> p(n);
    for (double& x : p) {
        std::cin >> x;
        x /= 100;
    }
    auto [mean, var] = block_mean_var(p);
    std::printf("%.9f %.9f\n", mean, var);
}
