#pragma once
#include <random>
#include <string>
struct Rng {
    std::mt19937_64 g;
    explicit Rng(const char* seed) : g(std::stoull(seed)) {}
    long long get(long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(g); }
};
