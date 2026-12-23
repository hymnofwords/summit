#pragma once
#include <chrono>
#include <cstdint>
#include <map>
#include <random>
#include <unordered_map>
#include <vector>

// [region tickets]
// Gives every distinct value its own random 64-bit ticket.
inline std::vector<std::uint64_t> draw_tickets(const std::vector<int>& values, std::uint64_t seed) {
    std::mt19937_64 rng(seed);
    std::unordered_map<int, std::uint64_t> ticket_of;
    std::vector<std::uint64_t> ticket;
    for (int v : values) {
        auto [it, is_new] = ticket_of.try_emplace(v, 0);
        if (is_new) it->second = rng();
        ticket.push_back(it->second);
    }
    return ticket;
}
// [endregion]

// [region prefix]
// sum[i] adds the tickets of the first i items; unsigned overflow wraps modulo 2^64.
struct MultisetPrints {
    std::vector<std::uint64_t> sum;
    MultisetPrints(const std::vector<int>& values, std::uint64_t seed) : sum(1, 0) {
        for (std::uint64_t t : draw_tickets(values, seed)) sum.push_back(sum.back() + t);
    }
    // Fingerprint of the items in positions [l, r], counted with repeats.
    std::uint64_t range(int l, int r) const { return sum[r + 1] - sum[l]; }
    bool same_stock(int l1, int r1, int l2, int r2) const {
        return r1 - l1 == r2 - l2 && range(l1, r1) == range(l2, r2);
    }
};
// [endregion]

// [region even]
// Segments in which every value occurs an even number of times.
inline long long even_segments(const std::vector<int>& values, std::uint64_t seed) {
    std::map<std::uint64_t, long long> seen{{0, 1}};  // the empty prefix
    std::uint64_t mask = 0;
    long long total = 0;
    for (std::uint64_t t : draw_tickets(values, seed)) {
        mask ^= t;               // a second copy of a ticket cancels the first
        total += seen[mask]++;   // every earlier prefix with the same mask closes a good segment
    }
    return total;
}
// [endregion]
