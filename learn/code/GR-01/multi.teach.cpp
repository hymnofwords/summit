// Many small graphs in one input, teaching version.
// Input: T (1 <= T <= 10^4), then T graphs. A graph is "n m" (1 <= n <= 10^5, 0 <= m <= 2*10^5, sum of n and of m over the file at most 2*10^5 each)
// followed by m lines "u v" (1 <= u, v <= n, loops allowed). For each graph print the largest degree (a loop adds 2),
// and how many nodes have that degree.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
int main() {
    int tests;
    std::cin >> tests;
    while (tests--) {
        int n, m;
        std::cin >> n >> m;
        std::vector<int> degree(n + 1, 0);                   // a fresh array for every graph: nothing is left over from the last one
        for (int i = 0; i < m; ++i) {
            int u, v;
            std::cin >> u >> v;
            ++degree[u];
            ++degree[v];                                      // a loop (u = v) is counted twice, as it should be
        }
        int best = *std::max_element(degree.begin() + 1, degree.end());
        int count = (int)std::count(degree.begin() + 1, degree.end(), best);
        std::cout << best << " " << count << "\n";
    }
}
// [endregion]
