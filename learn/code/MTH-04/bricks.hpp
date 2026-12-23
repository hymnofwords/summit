#pragma once

// [region rule]
// Can an m by n floor be covered exactly by a by b bricks, turned either way?
inline bool splits(long long length, long long a, long long b) {  // length = a*x + b*y with x, y >= 0
    for (long long x = 0; x <= b && a * x <= length; ++x)
        if ((length - a * x) % b == 0) return true;
    return false;
}
inline bool can_tile(long long m, long long n, long long a, long long b) {
    bool a_fits = m % a == 0 || n % a == 0;  // forced by colouring with a colours
    bool b_fits = m % b == 0 || n % b == 0;  // forced by colouring with b colours
    return a_fits && b_fits && splits(m, a, b) && splits(n, a, b);
}
// [endregion]
