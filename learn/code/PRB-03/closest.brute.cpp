#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) std::cin >> x[i] >> y[i];
    long long best = -1;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < i; ++j) {
            long long d = (x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]);
            best = best < 0 ? d : std::min(best, d);
        }
    std::cout << best << '\n';
}
