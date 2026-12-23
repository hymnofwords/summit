#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <utility>
#include <vector>
// Tries all 2^m direction choices and keeps the smallest total.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> roads(m);
    for (auto& [a, b] : roads) std::cin >> a >> b;
    int best = 1000000;
    for (int mask = 0; mask < (1 << m); ++mask) {
        std::vector<int> diff(n + 1, 0);
        for (int i = 0; i < m; ++i) {
            auto [a, b] = roads[i];
            if (mask >> i & 1) std::swap(a, b);
            ++diff[a], --diff[b];
        }
        int total = 0;
        for (int d : diff) total += std::abs(d);
        best = std::min(best, total);
    }
    std::cout << best << '\n';
}
