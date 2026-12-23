#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>
int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::sort(a.begin(), a.end());
    double total = 0, below = 0;
    for (int i = 0; i < n; ++i) {
        // chance that the best pick is at most the (i+1)-th smallest card
        double up_to = std::pow(static_cast<double>(i + 1) / n, k);
        total += a[i] * (up_to - below);
        below = up_to;
    }
    std::printf("%.9f\n", total);
}
