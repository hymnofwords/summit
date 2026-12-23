// Longest cycle by trying every simple path from its smallest vertex.
#include <algorithm>
#include <iostream>
#include <vector>
int n, best = 0;
std::vector<std::vector<int>> g;
std::vector<char> used;
void go(int start, int v, int len) {
    if (best >= 0)
        for (int to : g[v]) {
            if (to == start && len >= 3) best = std::max(best, len);
            if (to > start && !used[to]) {
                used[to] = 1;
                go(start, to, len + 1);
                used[to] = 0;
            }
        }
}
int main() {
    int m, k;
    std::cin >> n >> m >> k;
    g.assign(n, {});
    used.assign(n, 0);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        g[u - 1].push_back(v - 1);
        g[v - 1].push_back(u - 1);
    }
    for (int s = 0; s < n && best < k + 1; ++s) go(s, s, 1);
    std::cout << (best >= k + 1 ? "OK" : "NONE") << '\n';
}
