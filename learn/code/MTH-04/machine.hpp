#pragma once
#include <cstdint>
#include <utility>

struct Run {
    std::uint64_t gcd;
    int steps;
};
// [region binary]
// State (x, y, twos). The quantity 2^twos * gcd(x, y) never changes.
inline Run binary_gcd(std::uint64_t x, std::uint64_t y) {  // x, y >= 1
    int twos = 0, steps = 0;
    while (x != y) {
        if (x % 2 == 0 && y % 2 == 0) x /= 2, y /= 2, ++twos;
        else if (x % 2 == 0) x /= 2;
        else if (y % 2 == 0) y /= 2;
        else if (x > y) x = (x - y) / 2;
        else y = (y - x) / 2;
        ++steps;
    }
    return {x << twos, steps};
}
// [endregion]
