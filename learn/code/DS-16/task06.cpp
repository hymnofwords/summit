#include <cmath>
#include <iostream>
#include <vector>
// "1 v x": add x to the value of v. "2 v": print the sum of the values of v's neighbours.
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<int>> adj(n), hubs(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u - 1].push_back(v - 1);
        adj[v - 1].push_back(u - 1);
    }
    int limit = static_cast<int>(std::sqrt(2.0 * m));
    for (int v = 0; v < n; ++v)
        for (int w : adj[v])
            if (static_cast<int>(adj[w].size()) > limit) hubs[v].push_back(w);
    std::vector<long long> value(n, 0), board(n, 0);
    for (int i = 0; i < q; ++i) {
        int kind, v;
        std::cin >> kind >> v;
        --v;
        if (kind == 1) {
            long long x;
            std::cin >> x;
            value[v] += x;
            for (int h : hubs[v]) board[h] += x;
        } else if (static_cast<int>(adj[v].size()) > limit) {
            std::cout << board[v] << '\n';
        } else {
            long long sum = 0;
            for (int w : adj[v]) sum += value[w];
            std::cout << sum << '\n';
        }
    }
}
