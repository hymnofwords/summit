#include <cstdio>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<double> p(n);
    for (double& x : p) {
        std::cin >> x;
        x /= 100;
    }
    std::vector<double> chance_of(n + 1, 0);
    for (int mask = 0; mask < (1 << n); ++mask) {
        double chance = 1;
        int blocks = 0;
        for (int i = 0; i < n; ++i) {
            bool lit = (mask >> i) & 1;
            chance *= lit ? p[i] : 1 - p[i];
            if (lit && (i == 0 || !((mask >> (i - 1)) & 1))) ++blocks;
        }
        chance_of[blocks] += chance;
    }
    double mean = 0, var = 0;
    for (int b = 0; b <= n; ++b) mean += b * chance_of[b];
    for (int b = 0; b <= n; ++b) var += (b - mean) * (b - mean) * chance_of[b];
    std::printf("%.9f %.9f\n", mean, var);
}
