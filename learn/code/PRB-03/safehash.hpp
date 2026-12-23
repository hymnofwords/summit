#pragma once
#include <chrono>
#include <cstdint>
#include <unordered_map>
#include <vector>

// [region hash]
// A hash for unordered_map that an input writer cannot predict.
struct SaltedHash {
    static std::uint64_t mix(std::uint64_t x) {  // the splitmix64 finaliser
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    std::size_t operator()(std::uint64_t x) const {
        static const std::uint64_t salt =
            static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
        return static_cast<std::size_t>(mix(x + salt));
    }
};
// Number of index pairs i < j holding equal values.
inline long long equal_pairs(const std::vector<long long>& a) {
    std::unordered_map<std::uint64_t, long long, SaltedHash> count;
    count.reserve(2 * a.size());
    long long pairs = 0;
    for (long long v : a) pairs += count[static_cast<std::uint64_t>(v)]++;
    return pairs;
}
// [endregion]
