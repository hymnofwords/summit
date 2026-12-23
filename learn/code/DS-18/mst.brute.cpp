#include <iostream>
#include "kruskal.brute.hpp"
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::tuple<int, int, int>> edges;
    while (m--) {
        int u, v, w;
        std::cin >> u >> v >> w;
        edges.emplace_back(w, u, v);
        Spanning r = spanning(n, edges, 1, n);
        std::cout << r.total << ' ' << r.groups << ' ';
        if (n > 1 && r.joined) std::cout << r.joined_at << '\n';
        else std::cout << "none\n";
    }
}
