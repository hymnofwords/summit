#include <iostream>
#include <set>
#include <utility>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<long long, long long>> f(static_cast<std::size_t>(n) + 1);
    for (int i = 1; i <= n; ++i) std::cin >> f[static_cast<std::size_t>(i)].first >> f[static_cast<std::size_t>(i)].second;
    std::vector<std::set<int>> adj(static_cast<std::size_t>(n) + 1);
    auto parents = [&](int s) {                      // parent of each vertex seen from s, 0 if unseen
        std::vector<int> par(static_cast<std::size_t>(n) + 1, 0), todo{s};
        par[static_cast<std::size_t>(s)] = s;
        while (!todo.empty()) {
            int x = todo.back();
            todo.pop_back();
            for (int y : adj[static_cast<std::size_t>(x)])
                if (!par[static_cast<std::size_t>(y)]) { par[static_cast<std::size_t>(y)] = x; todo.push_back(y); }
        }
        return par;
    };
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        const auto i = static_cast<std::size_t>(u);
        if (type == 3) { std::cin >> f[i].first >> f[i].second; continue; }
        int v;
        std::cin >> v;
        const auto j = static_cast<std::size_t>(v);
        if (type == 1) {
            if (!parents(u)[j]) { adj[i].insert(v); adj[j].insert(u); }
        } else if (type == 2) {
            adj[i].erase(v);
            adj[j].erase(u);
        } else {
            long long x;
            std::cin >> x;
            const auto par = parents(v);             // walk from u towards v
            if (!par[i]) { std::cout << -1 << '\n'; continue; }
            for (int y = u;; y = par[static_cast<std::size_t>(y)]) {
                x = (f[static_cast<std::size_t>(y)].first * x + f[static_cast<std::size_t>(y)].second) % 998244353;
                if (y == v) break;
            }
            std::cout << x << '\n';
        }
    }
}
