#include <iostream>
#include <set>
#include <utility>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> code(n - 2);
    for (int& v : code) std::cin >> v;
    std::vector<bool> gone(n + 1, false);
    std::set<std::pair<int, int>> edges;
    for (std::size_t i = 0; i < code.size(); ++i) {
        for (int leaf = 1; leaf <= n; ++leaf) {          // the smallest label not needed later
            bool needed = false;
            for (std::size_t j = i; j < code.size(); ++j) needed = needed || code[j] == leaf;
            if (gone[leaf] || needed) continue;
            gone[leaf] = true;
            edges.insert({std::min(leaf, code[i]), std::max(leaf, code[i])});
            break;
        }
    }
    std::vector<int> left;
    for (int v = 1; v <= n; ++v)
        if (!gone[v]) left.push_back(v);
    edges.insert({left[0], left[1]});
    for (auto [u, v] : edges) std::cout << u << '-' << v << ' ';
    std::cout << '\n';
    for (int v : code) std::cout << v << ' ';
    std::cout << '\n';
}
