#pragma once
#include <bit>
#include <cstdint>
#include <vector>

using Word = std::uint64_t;

// [region residues]
// A set of numbers 0 .. n-1 that changes, with the question
// "how many members leave remainder r when divided by k?"
struct Residues {
    int n, limit;                                // k < limit is "small"; limit <= 64
    std::vector<Word> live;
    std::vector<std::vector<Word>> every;        // every[k] marks 0, k, 2k, ...

    Residues(int size, int small = 64)
        : n(size), limit(small), live((size + 63) / 64, 0), every(small) {
        for (int k = 1; k < limit; ++k) {
            every[k].assign(live.size(), 0);
            for (int x = 0; x < n; x += k) every[k][x / 64] |= Word{1} << (x % 64);
        }
    }
    void toggle(int x) { live[x / 64] ^= Word{1} << (x % 64); }

    int count(int k, int r) const {              // 0 <= r < k
        int total = 0;
        if (k < limit) {                         // small k: many members, so AND words
            Word carry = 0;                      // bits pushed out of the word before
            for (std::size_t w = 0; w < live.size(); ++w) {
                Word shifted = every[k][w] << r | carry;
                carry = r ? every[k][w] >> (64 - r) : 0;
                total += std::popcount(live[w] & shifted);
            }
        } else {                                 // large k: few places, so visit each
            for (int x = r; x < n; x += k) total += int(live[x / 64] >> (x % 64) & 1);
        }
        return total;
    }
};
// [endregion]
