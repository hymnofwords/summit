#include <algorithm>
#include <iostream>
#include "main.hpp"
#include "exact.hpp"

int main() {
    Input in = read_input();
    int n = in.g.size();
    if (exact_treewidth(in.g) > 2) {
        std::cout << -1 << '\n';
        return 0;
    }
    long long best = 0;
    for (int mask = 0; mask < 1 << n; ++mask) {
        long long sum = 0;
        bool fine = true;
        for (int u = 0; u < n; ++u) {
            if (!(mask >> u & 1)) continue;
            sum += in.weight[u];
            for (int v : in.g.next[u]) fine = fine && !(mask >> v & 1);
        }
        if (fine) best = std::max(best, sum);
    }
    std::cout << best << '\n';
}
