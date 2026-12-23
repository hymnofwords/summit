#include <functional>
#include <iostream>
#include <vector>

int main() {
    int left, right, m;
    std::cin >> left >> right >> m;
    std::vector<std::vector<int>> g(left);
    for (int i = 0, a, b; i < m; ++i) { std::cin >> a >> b; g[a].push_back(b); }
    std::vector<int> owner(right, -1);
    int size = 0;
    for (int s = 0; s < left; ++s) {
        std::vector<char> seen(right, 0);
        std::function<bool(int)> place = [&](int u) {
            for (int v : g[u]) {
                if (seen[v]) continue;
                seen[v] = 1;
                if (owner[v] < 0 || place(owner[v])) { owner[v] = u; return true; }
            }
            return false;
        };
        size += place(s);
    }
    std::cout << size << '\n';
}
