#include <iostream>
#include <map>
#include <vector>
int main() {
    int n, colours;
    std::cin >> n >> colours;
    std::vector<int> colour(n);
    for (auto& c : colour) std::cin >> c;
    std::vector<std::vector<int>> adj(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int v = 0; v < n; ++v) {
        std::map<int, int> count;
        std::vector<std::pair<int, int>> stack{{v, -1}};
        // the parent of v: first step on the walk towards vertex 0
        std::vector<int> par(n, -1), seen{0};
        for (size_t i = 0; i < seen.size(); ++i)
            for (int w : adj[seen[i]])
                if (w != par[seen[i]]) { par[w] = seen[i]; seen.push_back(w); }
        stack = {{v, par[v]}};
        while (!stack.empty()) {
            auto [u, p] = stack.back();
            stack.pop_back();
            ++count[colour[u]];
            for (int w : adj[u])
                if (w != p) stack.push_back({w, u});
        }
        int best = 0, which = 0;
        for (auto [c, k] : count)
            if (k > best) { best = k; which = c; }
        std::cout << which << ' ' << best << ' ' << count.size() << '\n';
    }
}
