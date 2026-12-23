// Cheapest copy of each road, teaching version.
// Input: n and m (1 <= n <= 10^5, 0 <= m <= 2*10^5), then m lines "u v w" (1 <= w <= 10^9): a road between u and v.
// Loops (u = v) are ignored. Several roads may join the same pair. Output: the number of distinct pairs that have a road,
// and the total weight of the cheapest road of every such pair.
#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;

int main() {
    int n, m;
    std::cin >> n >> m;
    (void)n;
    std::vector<std::array<int, 3>> roads;                       // (smaller end, larger end, weight)
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        std::cin >> u >> v >> w;
        if (u == v) continue;
        roads.push_back({std::min(u, v), std::max(u, v), w});
    }
    std::sort(roads.begin(), roads.end());                       // equal pairs end up together, cheapest first
    int pairs = 0;
    ll total = 0;
    for (size_t i = 0; i < roads.size(); ++i) {
        if (i > 0 && roads[i][0] == roads[i - 1][0] && roads[i][1] == roads[i - 1][1]) continue;   // not the first of its pair
        ++pairs;
        total += roads[i][2];
    }
    std::cout << pairs << " " << total << "\n";
}
// [endregion]
