#pragma once
#include <cstdint>
#include <random>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;
constexpr long long PRIME = 2147483647;  // 2^31 - 1

// [region check]
// Entries in [0, PRIME). Returns false only when A*B != C (mod PRIME).
// Returns true for a wrong C with probability at most (1 / PRIME)^rounds.
inline bool product_looks_right(const Matrix& a, const Matrix& b, const Matrix& c, int rounds, std::mt19937_64& rng) {
    int n = static_cast<int>(a.size());
    auto times = [n](const Matrix& m, const std::vector<long long>& v) {
        std::vector<long long> out(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) out[i] = (out[i] + m[i][j] * v[j]) % PRIME;
        return out;
    };
    std::uniform_int_distribution<long long> draw(0, PRIME - 1);
    while (rounds--) {
        std::vector<long long> r(n);
        for (long long& v : r) v = draw(rng);
        if (times(a, times(b, r)) != times(c, r)) return false;  // a certain "no"
    }
    return true;  // a very likely "yes"
}
// [endregion]
