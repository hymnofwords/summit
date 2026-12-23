#include <cstdio>
#include <iostream>
int main() {
    int n;
    std::cin >> n;
    // E[i] = 1 + p E[i+1] + (1-p) E[0]. Walking upwards: E[0] = cost[i] + E[i].
    // cost(i+1) = (cost(i) + 1) / p_i, starting with cost(0) = 0.
    double cost = 0;
    for (int i = 0; i < n; ++i) {
        int percent;
        std::cin >> percent;
        cost = (cost + 1) * 100.0 / percent;
    }
    std::printf("%.9f\n", cost);
}
