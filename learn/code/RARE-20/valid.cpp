// Reads a graph and a candidate decomposition; prints the first broken rule, or 0.
#include <iostream>
#include <utility>
#include <vector>
#include "check.hpp"

int main() {
    int n = 0, m = 0, k = 0;
    std::cin >> n >> m >> k;
    Graph g = read_edges(n, m);
    std::vector<std::vector<int>> bag(k);
    for (auto& b : bag) {
        int size = 0;
        std::cin >> size;
        b.resize(size);
        for (int& v : b) std::cin >> v, --v;
    }
    std::vector<std::pair<int, int>> links;
    int i = 0, j = 0;
    while (std::cin >> i >> j) links.push_back({i - 1, j - 1});
    std::cout << broken_rule(g, bag, links) << '\n';
}
