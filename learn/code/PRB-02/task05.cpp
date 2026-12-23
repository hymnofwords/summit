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
    double mean = 0, var = 0;
    for (int i = 0; i + 1 < n; ++i) {
        double q = p[i] * p[i + 1];
        mean += q;
        var += q * (1 - q);
        if (i + 2 < n) {  // pairs i and i+1 share the middle coin
            double both = p[i] * p[i + 1] * p[i + 2];
            var += 2 * (both - q * p[i + 1] * p[i + 2]);
        }
    }
    std::printf("%.9f %.9f\n", mean, var);
}
