#pragma once
#include <random>
#include <string>
struct Rng {
    std::mt19937_64 g;
    explicit Rng(const char* seed) : g(std::stoull(seed)) {}
    int get(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(g); }
};
