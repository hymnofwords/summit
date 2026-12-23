#pragma once
#include <cstdint>

// [region compact]
// Contest form for values below 2^60. add(x) is true when x was new.
struct Basis {
    std::uint64_t p[60]{};
    int rank = 0;
    bool add(std::uint64_t x) {
        for (int b = 59; b >= 0; --b) {
            if (!((x >> b) & 1)) continue;
            if (!p[b]) { p[b] = x; ++rank; return true; }
            x ^= p[b];
        }
        return false;
    }
};
// [endregion]
