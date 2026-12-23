#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> adj(n, 0);
    while (m--) {
        int a, b;
        std::cin >> a >> b;
        adj[a] |= 1 << b;
        adj[b] |= 1 << a;
    }
    std::vector<int> best(1 << n, 0);
    for (int set = 1; set < (1 << n); ++set) {
        int v = __builtin_ctz(set), rest = set & (set - 1);
        best[set] = best[rest];
        for (int w = v + 1; w < n; ++w)
            if ((rest >> w & 1) && (adj[v] >> w & 1)) best[set] = std::max(best[set], 1 + best[rest ^ (1 << w)]);
    }
    int all = (1 << n) - 1;
    std::cout << best[all] << '\n';
    for (int v = 0; v < n; ++v) std::cout << (best[all ^ (1 << v)] == best[all]);
    std::cout << '\n';
}
