#include <cstdlib>
#include <iostream>
#include "orient.hpp"
// Input: n m, m roads "a b" (towns 1..n). Output: the total of |out - in|, after checking the directions.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> roads(m);
    for (auto& [a, b] : roads) std::cin >> a >> b, --a, --b;
    auto way = balance(n, roads);
    std::vector<int> diff(n, 0);
    for (int i = 0; i < m; ++i) {
        auto [a, b] = way[i];
        bool same = (a == roads[i].first && b == roads[i].second) || (b == roads[i].first && a == roads[i].second);
        if (!same) return 1;
        ++diff[a], --diff[b];
    }
    int total = 0;
    for (int d : diff) {
        if (std::abs(d) > 1) return 1;
        total += std::abs(d);
    }
    std::cout << total << '\n';
}
