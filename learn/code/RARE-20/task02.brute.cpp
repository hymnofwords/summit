#include <iostream>
#include <utility>
#include <vector>

int main() {
    int n = 0, m = 0, k = 0;
    std::cin >> n >> m >> k;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    long long all = 1, good = 0;
    for (int i = 0; i < n; ++i) all *= 3;
    for (long long code = 0; code < all; ++code) {
        std::vector<int> colour(n + 1);
        long long c = code;
        for (int v = 1; v <= n; ++v) colour[v] = int(c % 3), c /= 3;
        bool fine = true;
        for (auto [u, v] : edges) fine = fine && colour[u] != colour[v];
        good += fine;
    }
    std::cout << good % 1000000007 << '\n';
}
