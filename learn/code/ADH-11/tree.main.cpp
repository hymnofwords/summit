#include <functional>
#include <iostream>
#include <numeric>
#include <set>
#include "tree.hpp"
// Input: n m, then m hidden edges (vertices 1..n). The program's own judge answers the questions.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::set<std::pair<int, int>> edges;
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        --a, --b;
        edges.insert({a, b});
        edges.insert({b, a});
    }
    long long asked = 0;
    auto tree = findTree(n, [&](const std::vector<int>& a, const std::vector<int>& b) {
        ++asked;
        for (int x : a)
            for (int y : b)
                if (edges.count({x, y})) return true;
        return false;
    });
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 0);
    std::function<int(int)> find = [&](int x) { return label[x] == x ? x : label[x] = find(label[x]); };
    if (static_cast<int>(tree.size()) != n - 1 || asked > findTreeLimit(n)) return 1;
    for (auto [a, b] : tree) {
        if (!edges.count({a, b}) || find(a) == find(b)) return 1;
        label[find(a)] = find(b);
    }
    std::cout << "OK\n";
}
