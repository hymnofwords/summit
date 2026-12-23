#include <cstdio>
#include <string>
#include "tree.hpp"
int main() {
    // 1-indexed for reading: 1 -(2,3), 2 -(4,5), 3 -(6)
    std::vector<std::vector<int>> adj{{1, 2}, {0, 3, 4}, {0, 5}, {1}, {1}, {2}};
    Tour t(6, adj);
    std::printf("| Position |");
    for (int i = 0; i < 12; ++i) std::printf(" %d |", i);
    std::printf("\n|---|");
    for (int i = 0; i < 12; ++i) std::printf("---:|");
    std::printf("\n| Vertex written |");
    for (int v : t.order) std::printf(" %d |", v + 1);
    std::printf("\n\n| Path asked | LCA | Slice of the tour | Vertices in slice (odd times kept) | Add by hand |\n|---|---:|---|---|---|\n");
    int asks[4][2] = {{2, 4}, {4, 5}, {4, 6}, {5, 5}};
    for (auto& a : asks) {
        int u = a[0] - 1, v = a[1] - 1;
        PathRange p = path_range(t, u, v);
        std::vector<int> times(6, 0);
        for (int i = p.l; i <= p.r; ++i) ++times[t.order[i]];
        std::string kept;
        for (int i = p.l; i <= p.r; ++i) {
            int x = t.order[i];
            if (times[x] == 1) kept += std::to_string(x + 1) + " ";
        }
        std::string extra = p.extra < 0 ? "nothing" : std::to_string(p.extra + 1);
        std::printf("| %d to %d | %d | [%d, %d] | %s| %s |\n", a[0], a[1], t.lca(u, v) + 1, p.l, p.r, kept.c_str(), extra.c_str());
    }
}
