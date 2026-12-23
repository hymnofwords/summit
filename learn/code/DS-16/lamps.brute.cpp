#include <set>
#include "graphio.hpp"
int main() {
    Graph g = read_graph();
    std::set<std::pair<int, int>> has;
    for (auto [u, v] : g.edges) has.insert({u, v}), has.insert({v, u});
    std::vector<int> lit(g.n, 0);
    for (int i = 0; i < g.q; ++i) {
        int kind, v;
        std::cin >> kind >> v;
        --v;
        if (kind == 1) lit[v] ^= 1;
        else {
            int sum = 0;
            for (int w = 0; w < g.n; ++w) sum += has.count({v, w}) && lit[w];
            std::cout << sum << '\n';
        }
    }
    long long t = 0;
    for (int a = 0; a < g.n; ++a)
        for (int b = a + 1; b < g.n; ++b)
            for (int c = b + 1; c < g.n; ++c) t += has.count({a, b}) && has.count({a, c}) && has.count({b, c});
    std::cout << t << '\n';
}
