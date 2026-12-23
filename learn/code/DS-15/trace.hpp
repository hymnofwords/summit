#pragma once
#include <cstdio>
#include <string>
#include "treap.hpp"

// Inserts with a chosen ticket, so traces are easy to follow.
inline void put(Treap& s, int key, unsigned ticket) {
    auto [a, b] = s.split(s.root, key);
    int v = s.make(key);
    s.t[v].pri = ticket;
    s.root = s.merge(s.merge(a, v), b);
}
inline std::string keys(const Treap& s, int v) {
    if (v == 0) return "";
    std::string a = keys(s, s.t[v].left), b = keys(s, s.t[v].right);
    std::string mid = std::to_string(s.t[v].key);
    return a + (a.empty() ? "" : " ") + mid + (b.empty() ? "" : " ") + b;
}
// Shape as key(left,right); "." is an empty side.
inline std::string shape(const Treap& s, int v) {
    if (v == 0) return ".";
    std::string out = std::to_string(s.t[v].key);
    if (s.t[v].left || s.t[v].right) out += "(" + shape(s, s.t[v].left) + ", " + shape(s, s.t[v].right) + ")";
    return out;
}
