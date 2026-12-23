#include <algorithm>
#include <iostream>
#include <numeric>
#include <set>
#include <utility>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::multiset<std::pair<int, int>> edges;
    while (q--) {
        char type;
        int u, v;
        std::cin >> type >> u >> v;
        if (type == '+') edges.insert(std::minmax(u, v));
        else if (type == '-') {
            auto it = edges.find(std::minmax(u, v));
            if (it != edges.end()) edges.erase(it);
        } else {
            std::vector<int> label(n + 1);
            std::iota(label.begin(), label.end(), 0);
            for (int round = 0; round < n; ++round)
                for (auto [a, b] : edges) label[a] = label[b] = std::min(label[a], label[b]);
            std::set<int> groups(label.begin() + 1, label.end());
            std::cout << groups.size() << ' ' << (label[u] == label[v]) << '\n';
        }
    }
}
