#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, m;
    long long leftCost, rightCost;
    std::cin >> n >> m >> leftCost >> rightCost;
    std::vector<long long> best(m, 0);
    for (int i = 0; i < n; ++i) {
        if (i) {
            for (int j = 1; j < m; ++j) best[j] = std::min(best[j], best[j - 1] + rightCost);
            for (int j = m - 2; j >= 0; --j) best[j] = std::min(best[j], best[j + 1] + leftCost);
        }
        for (auto& b : best) { long long p; std::cin >> p; b += p; }
    }
    std::cout << *std::min_element(best.begin(), best.end()) << '\n';
}
