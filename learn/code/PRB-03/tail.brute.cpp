#include <cstdio>
#include <iostream>
int main() {
    int n, num, need;
    std::cin >> n >> num >> need;
    double p = num / 10.0, total = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int s = __builtin_popcount(mask);
        if (s < need) continue;
        double w = 1;
        for (int i = 0; i < n; ++i) w *= (mask >> i & 1) ? p : 1 - p;
        total += w;
    }
    std::printf("%.9f bounded\n", total);
}
