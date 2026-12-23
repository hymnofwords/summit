#pragma once
#include <algorithm>
#include <cstdint>
#include <random>
#include <vector>

// [region family]
constexpr std::uint64_t MERSENNE = (std::uint64_t{1} << 31) - 1;  // a prime above every key

struct UniversalHash {  // h(x) = ((a x + b) mod p) mod m, for keys 0 <= x < p
    std::uint64_t a, b, m;
    UniversalHash(std::uint64_t slots, std::mt19937_64& rng)
        : a(std::uniform_int_distribution<std::uint64_t>(1, MERSENNE - 1)(rng)),
          b(std::uniform_int_distribution<std::uint64_t>(0, MERSENNE - 1)(rng)),
          m(slots) {}
    std::uint64_t operator()(std::uint64_t x) const { return (a * x + b) % MERSENNE % m; }
};
// [endregion]

// [region table]
struct ChainedSet {
    UniversalHash h;
    std::vector<std::vector<std::uint32_t>> slot;
    ChainedSet(std::size_t slots, std::mt19937_64& rng) : h(slots, rng), slot(slots) {}
    bool contains(std::uint32_t x) const {
        const auto& chain = slot[h(x)];
        return std::find(chain.begin(), chain.end(), x) != chain.end();
    }
    void insert(std::uint32_t x) {
        if (!contains(x)) slot[h(x)].push_back(x);
    }
    void erase(std::uint32_t x) {
        auto& chain = slot[h(x)];
        chain.erase(std::remove(chain.begin(), chain.end(), x), chain.end());
    }
};
// [endregion]

// [region perfect]
// Fixed set of distinct keys below 2^31 - 1: two levels, at most two probes per lookup.
struct PerfectSet {
    struct Bucket { UniversalHash h; std::vector<std::int64_t> cell; };
    UniversalHash top;
    std::vector<Bucket> bucket;
    PerfectSet(const std::vector<std::uint32_t>& keys, std::mt19937_64& rng)
        : top(std::max<std::size_t>(1, keys.size()), rng) {
        std::size_t n = top.m;
        std::vector<std::vector<std::uint32_t>> group;
        while (true) {  // redraw until the squared bucket sizes fit in 4n cells
            group.assign(n, {});
            for (std::uint32_t x : keys) group[top(x)].push_back(x);
            std::size_t cells = 0;
            for (const auto& g : group) cells += g.size() * g.size();
            if (cells <= 4 * n) break;
            top = UniversalHash(n, rng);
        }
        for (const auto& g : group) {
            Bucket one{UniversalHash(std::max<std::size_t>(1, g.size() * g.size()), rng), {}};
            while (true) {  // redraw until the bucket has no collision at all
                one.cell.assign(one.h.m, -1);
                bool clash = false;
                for (std::uint32_t x : g) {
                    std::int64_t& c = one.cell[one.h(x)];
                    clash = clash || c != -1;
                    c = x;
                }
                if (!clash) break;
                one.h = UniversalHash(one.h.m, rng);
            }
            bucket.push_back(one);
        }
    }
    bool contains(std::uint32_t x) const {
        const Bucket& one = bucket[top(x)];
        return one.cell[one.h(x)] == static_cast<std::int64_t>(x);
    }
};
// [endregion]
