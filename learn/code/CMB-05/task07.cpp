#include <iostream>
#include "series.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int top, m;
    std::cin >> top >> m;
    std::vector<std::pair<int, int>> kind(m);
    std::vector<long long> dp(top + 1, 0);
    dp[0] = 1;
    for (auto& [w, c] : kind) {
        std::cin >> w >> c;
        add_kind(dp, w, c);
    }
    for (int i = 0; i < m; ++i) {
        std::vector<long long> without = dp;
        remove_kind(without, kind[i].first, kind[i].second);
        std::cout << without[top] << (i + 1 < m ? ' ' : '\n');
    }
}
