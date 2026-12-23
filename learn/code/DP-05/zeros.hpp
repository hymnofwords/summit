#pragma once
#include <vector>
#include "digits.hpp"

// How many zero digits are written when listing 0, 1, ..., n. The number 0 is written "0".
// [region started]
struct Zeros {
    struct Tally { long long numbers = 0, hits = 0; };
    std::vector<int> limit;
    std::vector<Tally> memo;  // free and already started states only
    std::vector<char> done;

    explicit Zeros(long long n) : limit(digits_of(n)), memo(limit.size()), done(limit.size(), 0) {}

    // started: a non-zero digit has been placed, so a later 0 is really written.
    Tally go(int pos, bool tight, bool started) {
        if (pos == (int)limit.size()) return {1, 0};
        if (!tight && started && done[pos]) return memo[pos];
        int top = tight ? limit[pos] : 9;
        Tally all;
        for (int d = 0; d <= top; ++d) {
            Tally rest = go(pos + 1, tight && d == top, started || d != 0);
            bool is_written_zero = d == 0 && started;
            all.numbers += rest.numbers;
            all.hits += rest.hits + (is_written_zero ? rest.numbers : 0);
        }
        if (!tight && started) { memo[pos] = all; done[pos] = 1; }
        return all;
    }
    // The all-blank path stands for the number 0, which writes one zero.
    long long count() { return go(0, true, false).hits + 1; }
};
// [endregion]
