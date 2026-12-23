#include <iostream>
#include <map>
#include "mopairs.hpp"
int main() {
    int n, q;
    std::cin >> n >> q;
    std::map<int, int> ids;
    auto id = [&](int v) { return ids.try_emplace(v, int(ids.size())).first->second; };
    std::vector<int> a(static_cast<std::size_t>(n));
    for (auto& x : a) { std::cin >> x; x = id(x); }
    std::vector<int> now = a;
    std::vector<Ask> asks;
    std::vector<Change> changes;
    while (q--) {
        int type, x, y;
        std::cin >> type >> x >> y;
        if (type == 1) {
            const int v = id(y);
            changes.push_back({x, now[static_cast<std::size_t>(x)], v});
            now[static_cast<std::size_t>(x)] = v;
        } else asks.push_back({x, y, int(changes.size()), int(asks.size())});
    }
    for (auto v : mo_pairs(a, int(ids.size()), asks, changes)) std::cout << v << '\n';
}
