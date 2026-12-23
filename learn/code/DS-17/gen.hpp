#pragma once
#include <iostream>
#include <random>
#include <string>
#include <utility>
struct Rng {
    std::mt19937_64 g;
    explicit Rng(const char* seed) : g(std::stoull(seed)) {}
    long long operator()(long long lo, long long hi) { return std::uniform_int_distribution<long long>(lo, hi)(g); }
    std::pair<long long, long long> range(long long lo, long long hi) {
        long long a = (*this)(lo, hi), b = (*this)(lo, hi);
        return a <= b ? std::pair{a, b} : std::pair{b, a};
    }
};
