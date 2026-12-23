// Input: n m words, then m edges "u v" with 1 <= u < v <= n.
#include <iostream>
#include "reach.hpp"
int main() {
    int n, m, words;
    std::cin >> n >> m >> words;
    std::vector<std::vector<int>> next(n);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        next[u - 1].push_back(v - 1);
    }
    for (int x : reach_counts(next, words)) std::cout << x << ' ';
    std::cout << '\n';
}
