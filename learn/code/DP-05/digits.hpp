#pragma once
#include <string>
#include <vector>
// The decimal digits of n, most significant first. n = 0 gives {0}.
inline std::vector<int> digits_of(long long n) {
    std::vector<int> d;
    for (char c : std::to_string(n)) d.push_back(c - '0');
    return d;
}
