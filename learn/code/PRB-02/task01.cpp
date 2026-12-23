#include <cmath>
#include <cstdio>
#include <iostream>
int main() {
    int n, m;
    std::cin >> n >> m;
    // one indicator per slot: two or more stickers landed in it
    double keep = 1.0 - 1.0 / n;
    double none = std::pow(keep, m);
    double one = m >= 1 ? m * (1.0 / n) * std::pow(keep, m - 1) : 0.0;
    std::printf("%.9f\n", n * (1.0 - none - one));
}
