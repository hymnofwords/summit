#pragma once
#include <iostream>
#include <vector>
#include "pairs.hpp"

// Input: n q, then the log, then q lines "l1 r1 l2 r2" (positions from 1).
inline void solve(int batch) {
    int n = 0, q = 0;
    std::cin >> n >> q;
    std::vector<int> log(n);
    for (int& x : log) std::cin >> x;
    std::vector<Question> asked(q);
    for (Question& a : asked) {
        std::cin >> a.l1 >> a.r1 >> a.l2 >> a.r2;
        --a.l1, --a.r1, --a.l2, --a.r2;
    }
    for (int x : common_items(log, asked, batch)) std::cout << x << '\n';
}
