#include <iostream>
#include "walk.hpp"
int main() {
    std::vector<long long> a = {3, -5, 4, 2, -1, 6, -8, 5};
    std::vector<Prefix> leaves;
    for (auto v : a) leaves.push_back(Prefix::item(v));
    CardTree<Prefix> t(leaves);
    long long target = 6;
    std::cout << "| At node | Still needed | Left child sum | Left child top | Move |\n|---|---|---|---|---|\n";
    int k = 1;
    while (k < t.size) {
        const Prefix& left = t.node[2 * k];
        std::cout << "| " << k << " | " << target << " | " << left.sum << " | " << left.top << " | ";
        if (left.top >= target) { k = 2 * k; std::cout << "left, to node " << k << " |\n"; }
        else { target -= left.sum; k = 2 * k + 1; std::cout << "right, to node " << k << ", need " << target << " |\n"; }
    }
    std::cout << "| " << k << " | " << target << " | — | — | leaf, so index " << k - t.size << " |\n";
}
