#pragma once
#include <cstdio>
#include <string>
#include "series.hpp"
// Print a residue as a small fraction when one exists (for readable tables).
inline std::string frac(int v) {
    for (int d = 1; d <= 5040; ++d) {
        int n = mul(v, d);
        if (n > MOD / 2) n -= MOD;
        if (n >= -100000 && n <= 100000) return std::to_string(n) + (d > 1 ? "/" + std::to_string(d) : "");
    }
    return std::to_string(v);
}
inline std::string row(const Poly& a) {
    std::string s;
    for (std::size_t i = 0; i < a.size(); ++i) s += (i ? ", " : "") + frac(a[i]);
    return s.empty() ? "(none)" : s;
}
