#include <iostream>
#include <utility>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<long long, long long>> f(static_cast<std::size_t>(n));
    for (auto& [a, b] : f) std::cin >> a >> b;
    std::vector<std::vector<int>> adj(static_cast<std::size_t>(n));
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[static_cast<std::size_t>(u)].push_back(v);
        adj[static_cast<std::size_t>(v)].push_back(u);
    }
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        if (type == 1) { std::cin >> f[static_cast<std::size_t>(u)].first >> f[static_cast<std::size_t>(u)].second; continue; }
        int v;
        long long x;
        std::cin >> v >> x;
        std::vector<int> par(static_cast<std::size_t>(n), -1), todo{v};
        par[static_cast<std::size_t>(v)] = v;
        for (std::size_t i = 0; i < todo.size(); ++i)
            for (int y : adj[static_cast<std::size_t>(todo[i])])
                if (par[static_cast<std::size_t>(y)] < 0) { par[static_cast<std::size_t>(y)] = todo[i]; todo.push_back(y); }
        for (int y = u;; y = par[static_cast<std::size_t>(y)]) {
            x = (f[static_cast<std::size_t>(y)].first * x + f[static_cast<std::size_t>(y)].second) % 998244353;
            if (y == v) break;
        }
        std::cout << x << '\n';
    }
}
