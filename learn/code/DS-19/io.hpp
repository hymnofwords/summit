#pragma once
#include <iostream>
#include <vector>
#include "fn.hpp"
inline Fn read_fn() {
    Fn f;
    std::cin >> f.a >> f.b;
    return f;
}
inline std::vector<Fn> read_fns(int n) {
    std::vector<Fn> v;
    while (n--) v.push_back(read_fn());
    return v;
}
