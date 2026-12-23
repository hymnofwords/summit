#pragma once
#include <random>
#include <string>
struct Rng {
    std::mt19937_64 g;
    explicit Rng(const char* seed) : g(std::stoull(seed)) {}
    long long get(long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(g); }
    long long bound() { return get(0, 3) ? get(0, 2000) : get(0, 100000); }
};
