#include <iostream>
#include "forest.hpp"
int main() {
    int n, k;
    long long m;
    std::cin >> n >> k >> m;
    std::vector<std::pair<int, int>> edges(k);
    for (auto& [u, v] : edges) {
        std::cin >> u >> v;
        --u, --v;
    }
    std::cout << trees_containing(n, edges, m) << '\n';
}
