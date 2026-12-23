#include <iostream>
#include "valtree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    std::vector<std::pair<int, long long>> ops(q);
    std::vector<int> all;
    for (auto& [type, x] : ops) {
        std::cin >> type >> x;
        if (type == 1) all.push_back(static_cast<int>(x));
    }
    ValueTree tree(all);
    for (auto [type, x] : ops) {
        int v = static_cast<int>(x);
        if (type == 1) tree.change(v, 1);
        else if (type == 2) { if (tree.copies(v) > 0) tree.change(v, -1); }
        else if (x >= tree.sum[1]) std::cout << tree.cnt[1] << '\n';
        else {
            long long budget = x;
            int node = 1, taken = 0;
            while (node < tree.size) {
                node *= 2;
                if (tree.sum[node] <= budget) {
                    budget -= tree.sum[node];
                    taken += tree.cnt[node];
                    ++node;
                }
            }
            // the budget is now below this leaf's total, so the division cannot take too many
            std::cout << taken + budget / tree.value[node - tree.size] << '\n';
        }
    }
}
