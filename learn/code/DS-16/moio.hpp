#pragma once
#include <cstdio>
#include <iostream>
#include "moupd.hpp"
// Input: n q, then n values in [0, n+q), then q lines: "1 pos value" (change) or "2 l r" (ask). 0-indexed.
template <class Stat>
void run_mo() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::vector<std::pair<int, int>> changes;
    std::vector<Query> queries;
    for (int i = 0; i < q; ++i) {
        int kind, x, y;
        std::cin >> kind >> x >> y;
        if (kind == 1) changes.push_back({x, y});
        else queries.push_back({x, y, static_cast<int>(changes.size()), static_cast<int>(queries.size())});
    }
    for (long long v : mo_with_updates(a, changes, queries, Stat(n + q), two_thirds_block(n)))
        std::cout << v << '\n';
}
template <class Stat>
void run_brute() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    for (int i = 0; i < q; ++i) {
        int kind, x, y;
        std::cin >> kind >> x >> y;
        if (kind == 1) { a[x] = y; continue; }
        Stat s(n + q);
        for (int j = x; j <= y; ++j) s.add(a[j]);
        std::cout << s.value() << '\n';
    }
}
