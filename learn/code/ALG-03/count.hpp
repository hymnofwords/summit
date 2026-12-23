#pragma once
#include <vector>
#include "basis.hpp"

const long long MOD = 998244353;

// [region power]
long long power_mod(long long a, long long e) {
    long long result = 1;
    for (a %= MOD; e > 0; e >>= 1, a = a * a % MOD)
        if (e & 1) result = result * a % MOD;
    return result;
}
// [endregion]

// [region solve]
struct SubsetCounts {
    std::uint64_t distinct_any;       // different values, empty subset allowed
    std::uint64_t distinct_nonempty;  // different values from non-empty subsets
    long long ways_each;              // subsets per reachable value, mod MOD
    long long sum_of_values;          // sum of XOR over all subsets, mod MOD
};

SubsetCounts count_subsets(const std::vector<std::uint64_t>& a) {
    XorBasis basis;
    std::uint64_t any_bit = 0;
    for (std::uint64_t x : a) {
        basis.insert(x);
        any_bit |= x;  // bit b appears somewhere
    }
    long long n = static_cast<long long>(a.size());
    SubsetCounts c{};
    c.distinct_any = 1ULL << basis.rank;
    // 0 needs a non-empty subset only if some number was rejected.
    c.distinct_nonempty = c.distinct_any - (basis.rank == n ? 1 : 0);
    c.ways_each = power_mod(2, n - basis.rank);
    c.sum_of_values = n == 0 ? 0 : static_cast<long long>(any_bit % MOD) * power_mod(2, n - 1) % MOD;
    return c;
}
// [endregion]
