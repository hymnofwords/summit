#include <iostream>
#include "mobius.hpp"
// Input: n m, then m item masks. Output: non-empty groups per exact union.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> items(m);
    for (int& x : items) std::cin >> x;
    auto ways = groups_by_union(n, items);
    for (auto x : ways) std::cout << x << ' ';
    std::cout << '\n';
    // Check the max sweep on the same masks: heaviest item fitting inside each mask.
    std::vector<long long> best(std::size_t{1} << n, -1);
    for (int i = 0; i < m; ++i) best[items[i]] = std::max<long long>(best[items[i]], i);
    best_below(best);
    for (auto x : best) std::cout << x << ' ';
    std::cout << '\n';
}
