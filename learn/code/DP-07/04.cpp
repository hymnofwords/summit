// Sites 1..n. A post at site i costs cost[i]. A stretch [l, r] with no post in it costs penalty w.
// Print the smallest total. This version keeps the candidates in a plain array.
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

// [region main]
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<long long> cost(n + 2, 0);             // site n + 1 is a free post past the end
    for (int i = 1; i <= n; ++i) std::cin >> cost[i];
    std::vector<std::vector<std::pair<int, long long>>> endingAt(n + 1);
    while (m--) {
        int l, r;
        long long w;
        std::cin >> l >> r >> w;
        endingAt[r].push_back({l, w});
    }

    std::vector<long long> value(n + 2, 0);            // value[j]: total if the latest post is at j
    long long dp = 0;                                  // site 0 is a free post before the start
    for (int i = 1; i <= n + 1; ++i) {
        for (auto [l, w] : endingAt[i - 1])            // these stretches now end before site i
            for (int j = 0; j < l; ++j) value[j] += w; // a latest post left of l missed them
        dp = cost[i] + *std::min_element(value.begin(), value.begin() + i);
        value[i] = dp;
    }
    std::cout << dp << '\n';
}
// [endregion]
