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
    double total = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        double chance = 1;
        int blocks = 0;
        bool before = false;
        for (int i = 0; i < n; ++i) {
            bool lit = (mask >> i) & 1;
            chance *= lit ? p[i] : 1 - p[i];
            if (lit && !before) ++blocks;
            before = lit;
        }
        total += chance * blocks;
    }
    std::printf("%.9f\n", total);
}
