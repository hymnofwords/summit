#include <iostream>
#include "moupd.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::vector<std::pair<int, int>> changes;
    std::vector<Query> queries;
    for (int i = 0; i < q; ++i) {
        int kind, x, y;
        std::cin >> kind >> x >> y;
        if (kind == 1) changes.push_back({x - 1, y});
        else queries.push_back({x - 1, y - 1, static_cast<int>(changes.size()), static_cast<int>(queries.size())});
    }
    for (long long v : mo_with_updates(a, changes, queries, ExactlyTwice(200001), two_thirds_block(n)))
        std::cout << v << '\n';
}
