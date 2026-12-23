#include <iostream>
#include "dynmst.hpp"
// Input: n m q, m edges "u v w", then q changes "id w" (ids from 1). Prints the forest weight after each.
int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    OfflineMst s;
    s.weight.resize(m);
    std::vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v >> s.weight[i];
        edges[i] = {u - 1, v - 1, i};
    }
    s.changes.resize(q);
    for (Change& c : s.changes) {
        std::cin >> c.id >> c.weight;
        --c.id;
    }
    s.answer.resize(q);
    s.solve(0, q - 1, n, edges, 0);
    for (long long a : s.answer) std::cout << a << '\n';
}
