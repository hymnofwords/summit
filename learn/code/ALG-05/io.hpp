#pragma once
#include <iostream>
#include "series.hpp"
inline Poly read_poly(int n) {
    Poly a(n);
    for (int& x : a) std::cin >> x;
    return a;
}
inline void print_poly(const Poly& a) {
    for (std::size_t i = 0; i < a.size(); ++i) std::cout << (i ? " " : "") << a[i];
    std::cout << '\n';
}
