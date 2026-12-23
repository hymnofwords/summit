#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> g(n, 0);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        g[u - 1] |= 1 << (v - 1);
        g[v - 1] |= 1 << (u - 1);
    }
    int best = 0;  // over all groups, the largest "fewest friends inside"
    for (int s = 1; s < (1 << n); ++s) {
        int low = n;
        for (int v = 0; v < n; ++v)
            if (s >> v & 1) low = std::min(low, __builtin_popcount(static_cast<unsigned>(g[v] & s)));
        best = std::max(best, low);
    }
    std::cout << best << '\n';
}
