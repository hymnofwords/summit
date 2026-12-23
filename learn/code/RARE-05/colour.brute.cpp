// Degeneracy by definition: over all vertex sets, the largest smallest degree.
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n = 0, m = 0;
    std::cin >> n >> m;
    long long skip = 0;
    for (int i = 0; i < 2 * n; ++i) std::cin >> skip;
    std::vector<int> near(n, 0);
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        near[u - 1] |= 1 << (v - 1);
        near[v - 1] |= 1 << (u - 1);
    }
    int best = 0;
    for (int set = 1; set < (1 << n); ++set) {
        int low = n;
        for (int v = 0; v < n && low > best; ++v)
            if (set >> v & 1) low = std::min(low, __builtin_popcount(unsigned(near[v] & set)));
        best = std::max(best, low);
    }
    std::cout << best << " proper\n";
}
