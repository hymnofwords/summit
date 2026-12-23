// Rule 3 straight from the definition: any bag on the path between two bags holding v holds v too.
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int n = 0, m = 0, k = 0;
    std::cin >> n >> m >> k;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    std::vector<std::vector<char>> has(k, std::vector<char>(n + 1, 0));
    for (int i = 0; i < k; ++i) {
        int size = 0, v = 0;
        std::cin >> size;
        while (size--) std::cin >> v, has[i][v] = 1;
    }
    std::vector<std::vector<int>> tree(k);
    int a = 0, b = 0;
    while (std::cin >> a >> b) tree[a - 1].push_back(b - 1), tree[b - 1].push_back(a - 1);
    for (int v = 1; v <= n; ++v) {
        bool anywhere = false;
        for (int i = 0; i < k; ++i) anywhere = anywhere || has[i][v];
        if (!anywhere) return std::cout << "1\n", 0;
    }
    for (auto [u, v] : edges) {
        bool together = false;
        for (int i = 0; i < k; ++i) together = together || (has[i][u] && has[i][v]);
        if (!together) return std::cout << "2\n", 0;
    }
    for (int from = 0; from < k; ++from) {
        std::vector<int> before(k, -2), todo{from};
        before[from] = -1;
        for (std::size_t t = 0; t < todo.size(); ++t)
            for (int y : tree[todo[t]])
                if (before[y] == -2) before[y] = todo[t], todo.push_back(y);
        for (int v = 1; v <= n; ++v) {
            if (!has[from][v]) continue;
            for (int to = 0; to < k; ++to) {
                if (!has[to][v]) continue;
                if (before[to] == -2) return std::cout << "3\n", 0;  // different trees
                for (int x = to; x >= 0; x = before[x])
                    if (!has[x][v]) return std::cout << "3\n", 0;
            }
        }
    }
    std::cout << "0\n";
}
