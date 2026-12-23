#pragma once
#include <cstdint>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

// [region odds]
// Chance that k items, each uniform over d boxes, all land in different boxes.
inline double all_different(long long k, long long d) {
    double chance = 1;
    for (long long i = 0; i < k && chance > 0; ++i) chance *= static_cast<double>(d - i) / static_cast<double>(d);
    return chance < 0 ? 0 : chance;
}
// Smallest k for which a shared box has chance at least one half.
inline long long half_way(long long d) {
    double chance = 1;
    long long k = 0;
    while (chance > 0.5) chance *= static_cast<double>(d - k++) / static_cast<double>(d);
    return k;
}
// [endregion]

// [region attack]
// Two different subsets (as bit masks) whose sums agree modulo m, or {0, 0} if tries run out.
// At most 62 numbers, each in [0, m).
inline std::pair<std::uint64_t, std::uint64_t> equal_subsets(const std::vector<long long>& a, long long m,
                                                             long long tries, std::mt19937_64& rng) {
    std::unordered_map<long long, std::uint64_t> first;  // sum -> the first mask that reached it
    std::uint64_t all = (std::uint64_t{1} << a.size()) - 1;
    while (tries--) {
        std::uint64_t mask = rng() & all;
        long long sum = 0;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (mask >> i & 1) sum = (sum + a[i]) % m;
        auto [it, is_new] = first.try_emplace(sum, mask);
        if (!is_new && it->second != mask) return {it->second, mask};
    }
    return {0, 0};
}
// [endregion]
