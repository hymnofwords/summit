#include <iostream>
#include <utility>
#include <vector>
// A connected graph always has a spanning tree; check connectivity by repeated spreading.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> e(m);
    for (auto& [a, b] : e) std::cin >> a >> b;
    std::vector<bool> got(n + 1, false);
    got[1] = true;
    for (int round = 0; round < n; ++round)
        for (auto [a, b] : e)
            if (got[a] || got[b]) got[a] = got[b] = true;
    bool all = true;
    for (int v = 1; v <= n; ++v) all = all && got[v];
    std::cout << (all ? "OK\n" : "NONE\n");
}
