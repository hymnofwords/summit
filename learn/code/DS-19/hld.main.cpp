#include <iostream>
#include "hld.hpp"
#include "io.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    const std::vector<Fn> booth = read_fns(n);
    std::vector<std::vector<int>> adj(static_cast<std::size_t>(n));
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[static_cast<std::size_t>(u)].push_back(v);
        adj[static_cast<std::size_t>(v)].push_back(u);
    }
    TreeBooths tree(adj, booth);
    while (q--) {
        int type, u;
        std::cin >> type >> u;
        if (type == 1) { tree.set(u, read_fn()); continue; }
        int v;
        long long x;
        std::cin >> v >> x;
        std::cout << tree.path(u, v)(x) << '\n';
    }
}
