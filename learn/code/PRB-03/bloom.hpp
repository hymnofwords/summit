#pragma once
#include <cmath>
#include <cstdint>
#include <vector>

// [region bloom]
// May answer "maybe present" wrongly; never says "absent" about an inserted key.
struct BloomFilter {
    std::vector<bool> bit;
    int probes;
    std::uint64_t salt;
    BloomFilter(std::size_t bits, int k, std::uint64_t seed) : bit(bits, false), probes(k), salt(seed) {}
    static std::uint64_t mix(std::uint64_t x) {  // the splitmix64 finaliser
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    std::size_t place(std::uint64_t key, int i) const {  // two hashes give as many probes as needed
        std::uint64_t first = mix(key ^ salt), step = mix(first) | 1;
        return static_cast<std::size_t>((first + static_cast<std::uint64_t>(i) * step) % bit.size());
    }
    void insert(std::uint64_t key) {
        for (int i = 0; i < probes; ++i) bit[place(key, i)] = true;
    }
    bool maybe_contains(std::uint64_t key) const {
        for (int i = 0; i < probes; ++i)
            if (!bit[place(key, i)]) return false;
        return true;
    }
};
// The usual estimate of the false-positive rate after n insertions.
inline double false_positive_estimate(double bits, double n, int k) {
    return std::pow(1 - std::exp(-k * n / bits), k);
}
// [endregion]
