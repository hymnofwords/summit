// Counts diagonal by diagonal.
#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int m, n, k;
    std::cin >> m >> n >> k;
    std::vector<long long> c(k, 0);
    for (int d = 0; d <= m + n - 2; ++d) c[d % k] += std::min({d + 1, m, n, m + n - 1 - d});
    for (auto x : c) std::cout << x << ' ';
    std::cout << '\n';
}
