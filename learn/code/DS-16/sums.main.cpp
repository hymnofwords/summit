#include <cstdlib>
#include <iostream>
#include "sums.hpp"
// Input: k target, then k lines "weight copies". Prints the best total and the number of totals.
int main() {
    int k, target;
    std::cin >> k >> target;
    std::vector<std::pair<int, int>> kinds(k);
    for (auto& [w, c] : kinds) std::cin >> w >> c;
    Best best = best_total(kinds, target);
    long long sum = 0;
    for (int i = 0; i < k; ++i) {
        if (best.used[i] < 0 || best.used[i] > kinds[i].second) std::abort();
        sum += 1LL * best.used[i] * kinds[i].first;
    }
    if (sum != best.total) std::abort();           // the recipe must really make the total
    std::cout << best.total << ' ' << count_totals(kinds) << '\n';
}
