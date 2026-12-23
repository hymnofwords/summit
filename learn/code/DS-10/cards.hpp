#pragma once
#include <algorithm>
#include "tree.hpp"

// [region run]
struct Run {
    int len = 0, pre = 0, suf = 0, best = 0;   // the all-zero card means "no seats"
    static Run seat(bool isFree) {
        int one = isFree ? 1 : 0;
        return {1, one, one, one};
    }
    static Run merge(const Run& a, const Run& b) {
        Run c;
        c.len = a.len + b.len;
        c.pre = (a.pre == a.len) ? a.len + b.pre : a.pre;   // left part all free: keep going
        c.suf = (b.suf == b.len) ? b.len + a.suf : b.suf;
        c.best = std::max({a.best, b.best, a.suf + b.pre});  // left, right, across
        return c;
    }
};
// [endregion]

// [region bracket]
struct Brackets {
    int open = 0, close = 0;   // unmatched '(' and unmatched ')'
    static Brackets letter(char ch) { return ch == '(' ? Brackets{1, 0} : Brackets{0, 1}; }
    static Brackets merge(const Brackets& a, const Brackets& b) {
        int paired = std::min(a.open, b.close);   // left openers meet right closers
        return {a.open + b.open - paired, a.close + b.close - paired};
    }
};
// [endregion]
