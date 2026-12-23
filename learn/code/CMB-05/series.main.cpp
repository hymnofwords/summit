#include <algorithm>
#include <iostream>
#include "series.hpp"
// Input: S m, m pairs (weight copies). Output: for each kind left out in turn, the ways to make S;
// then the ways with every kind.
int main() {
    int top, m;
    std::cin >> top >> m;
    std::vector<std::pair<int, int>> kind(m);
    std::vector<long long> dp(top + 1, 0);
    dp[0] = 1;
    for (auto& [w, c] : kind) {
        std::cin >> w >> c;
        add_kind(dp, w, c);
    }
    for (auto [w, c] : kind) {
        std::vector<long long> without = dp;
        remove_kind(without, w, c);
        std::cout << without[top] << ' ';
    }
    std::cout << dp[top] << '\n';
}
