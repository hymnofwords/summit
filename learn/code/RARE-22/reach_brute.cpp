// One search from every vertex.
#include <iostream>
#include <vector>
int main() {
    int n, m, words;
    std::cin >> n >> m >> words;
    std::vector<std::vector<int>> next(n);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        next[u - 1].push_back(v - 1);
    }
    for (int s = 0; s < n; ++s) {
        std::vector<char> seen(n, 0);
        std::vector<int> stack{s};
        seen[s] = 1;
        int count = 0;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            ++count;
            for (int u : next[v])
                if (!seen[u]) seen[u] = 1, stack.push_back(u);
        }
        std::cout << count << ' ';
    }
    std::cout << '\n';
}
