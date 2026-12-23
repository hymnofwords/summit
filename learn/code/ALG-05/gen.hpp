#pragma once
#include <cstdlib>
#include <iostream>
#include <random>
inline std::mt19937 rng;
inline int pick(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); }
// Coefficients are often small, sometimes near MOD, sometimes zero.
inline int coeff() {
    int kind = pick(0, 9);
    if (kind == 0) return 0;
    if (kind == 1) return 998244352 - pick(0, 2);
    if (kind == 2) return pick(0, 998244352);
    return pick(0, 5);
}
inline int length() { return pick(0, 9) == 0 ? pick(70, 300) : pick(1, 20); }  // long ones reach the NTT branch
