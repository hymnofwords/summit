#include <iostream>
#include <map>
#include "distinct.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    std::vector<std::vector<std::pair<int, int>>> at(n);   // at[r] = (l, question number)
    for (int i = 0; i < q; ++i) {
        int l, r;
        std::cin >> l >> r;
        at[r].push_back({l, i});
    }
    Fenwick tree(n);
    std::map<int, std::pair<int, int>> last;   // value -> (latest, second latest), -1 = none
    std::vector<long long> answer(q);
    for (int r = 0; r < n; ++r) {
        int v = a[r];
        auto [it, fresh] = last.try_emplace(v, -1, -1);
        auto [newest, older] = it->second;
        if (older >= 0) tree.add(older, v);                          // its -v is cancelled
        if (newest >= 0) tree.add(newest, -2LL * v);                 // +v becomes -v
        tree.add(r, v);
        it->second = {r, newest};
        for (auto [l, id] : at[r]) answer[id] = tree.prefix(r + 1) - tree.prefix(l);
    }
    for (long long x : answer) std::cout << x << '\n';
}
