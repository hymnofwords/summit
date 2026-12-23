#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> all;
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v) all.push_back({u, v});
    long long good = 0;
    for (long long mask = 0; mask < (1LL << all.size()); ++mask) {
        std::vector<int> root(n);
        std::iota(root.begin(), root.end(), 0);
        auto find = [&](int v) {
            while (root[v] != v) v = root[v];
            return v;
        };
        int parts = n;
        for (std::size_t i = 0; i < all.size(); ++i)
            if ((mask >> i) & 1) {
                int a = find(all[i].first), b = find(all[i].second);
                if (a != b) root[a] = b, --parts;
            }
        good += parts == 1;
    }
    std::cout << good % 1000000007 << '\n';
}
