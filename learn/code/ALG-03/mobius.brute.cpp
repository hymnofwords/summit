#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> items(m);
    for (int& x : items) std::cin >> x;
    std::vector<long long> ways(1 << n, 0);
    for (int g = 1; g < (1 << m); ++g) {
        int u = 0;
        for (int i = 0; i < m; ++i)
            if ((g >> i) & 1) u |= items[i];
        ++ways[u];
    }
    for (auto x : ways) std::cout << x % 998244353 << ' ';
    std::cout << '\n';
    for (int mask = 0; mask < (1 << n); ++mask) {
        int best = -1;
        for (int i = 0; i < m; ++i)
            if ((items[i] | mask) == mask) best = std::max(best, i);
        std::cout << best << ' ';
    }
    std::cout << '\n';
}
