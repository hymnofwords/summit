// Task 01: is this a tree decomposition? Print "OK width" or "NO rule".
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
#include "check.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n = 0, m = 0, k = 0;
    std::cin >> n >> m >> k;
    Graph g = read_edges(n, m);
    std::vector<std::vector<int>> bag(k);
    int width = -1;
    for (auto& b : bag) {
        int size = 0;
        std::cin >> size;
        width = std::max(width, size - 1);
        b.resize(size);
        for (int& v : b) std::cin >> v, --v;
    }
    std::vector<std::pair<int, int>> links(k - 1);
    for (auto& [i, j] : links) std::cin >> i >> j, --i, --j;
    int rule = broken_rule(g, bag, links);
    if (rule == 0) std::cout << "OK " << width << '\n';
    else std::cout << "NO " << rule << '\n';
}
