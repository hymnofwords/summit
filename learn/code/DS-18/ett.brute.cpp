#include <iostream>
#include "forest.brute.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> val(n + 1, 0);
    PlainForest f(n);
    auto total = [&](int u, int from) {
        std::vector<int> seen;
        f.side(u, from, seen);
        long long sum = 0;
        for (int x : seen) sum += val[x];
        return std::pair<std::size_t, long long>{seen.size(), sum};
    };
    while (q--) {
        int type, u, v;
        std::cin >> type >> u >> v;
        if (type == 1) std::cout << f.link(u, v) << '\n';
        else if (type == 2) std::cout << f.cut(u, v) << '\n';
        else if (type == 4) val[u] = v;
        else if (type == 3) {
            auto [size, sum] = total(u, 0);
            std::cout << size << ' ' << sum << '\n';
        } else if (f.adj[v].count(u)) std::cout << total(u, v).second << '\n';
        else std::cout << "no edge\n";
    }
}
