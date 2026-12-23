#pragma once
#include <cstdlib>
#include <string>

// Put + or - in front of each of 1, 2, ..., n so that the total is s.
// [region solve]
bool choose_signs(long long n, long long s, std::string& sign) {
    long long all = n * (n + 1) / 2;
    if (std::llabs(s) > all || (all - s) % 2 != 0) return false;
    long long need = (all - s) / 2;          // the numbers marked '-' must add to this
    sign.assign(static_cast<std::size_t>(n), '+');
    for (long long v = n; v >= 1; --v)
        if (v <= need) {                     // take it whenever it still fits
            sign[static_cast<std::size_t>(v - 1)] = '-';
            need -= v;
        }
    return true;
}
// [endregion]
