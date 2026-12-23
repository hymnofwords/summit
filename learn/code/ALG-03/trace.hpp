#pragma once
#include <cstdio>
#include <string>
inline std::string bits(unsigned long long x, int w) {
    std::string s;
    for (int b = w - 1; b >= 0; --b) s += (x >> b) & 1 ? '1' : '0';
    return s;
}
