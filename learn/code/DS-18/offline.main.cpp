#include <iostream>
#include "offline.hpp"
// Input: n q, then q lines "+ u v", "- u v" or "? u v".
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<Op> ops(q);
    for (Op& o : ops) std::cin >> o.type >> o.u >> o.v;
    for (auto [groups, joined] : offline_connectivity(n, ops)) std::cout << groups << ' ' << joined << '\n';
}
