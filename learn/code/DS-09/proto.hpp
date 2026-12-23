#pragma once
// Shared input format for the stress programs: n q, n values, then q lines "type l r x y".
#include <iostream>
#include <vector>
struct Input {
    struct Q { int type, l, r; long long x, y; };
    std::vector<long long> a;
    std::vector<Q> q;
    Input() {
        int n = 0, m = 0;
        std::cin >> n >> m;
        a.resize(n);
        for (auto& v : a) std::cin >> v;
        q.resize(m);
        for (auto& o : q) std::cin >> o.type >> o.l >> o.r >> o.x >> o.y;
    }
};
