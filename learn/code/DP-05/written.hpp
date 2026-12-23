#pragma once
#include <vector>
#include "digits.hpp"

// How many times the digit `want` (1..9) is written when listing 0, 1, ..., n.
// [region pair]
struct Tally { long long numbers = 0, hits = 0; };

struct Written {
    std::vector<int> limit;
    int want;
    std::vector<Tally> memo;  // by position, for free states
    std::vector<char> done;

    Written(long long n, int digit)
        : limit(digits_of(n)), want(digit), memo(limit.size()), done(limit.size(), 0) {}

    // Over all ways to finish from pos: how many numbers, and how many `want` digits
    // they write from pos onwards.
    Tally go(int pos, bool tight) {
        if (pos == (int)limit.size()) return {1, 0};
        if (!tight && done[pos]) return memo[pos];
        int top = tight ? limit[pos] : 9;
        Tally all;
        for (int d = 0; d <= top; ++d) {
            Tally rest = go(pos + 1, tight && d == top);
            all.numbers += rest.numbers;
            all.hits += rest.hits + (d == want ? rest.numbers : 0);  // d is in every one
        }
        if (!tight) { memo[pos] = all; done[pos] = 1; }
        return all;
    }
};

// Times `want` is written in a, a+1, ..., b. 0 <= a <= b <= 10^15.
inline long long written_in(long long a, long long b, int want) {
    long long upto_b = Written(b, want).go(0, true).hits;
    long long below_a = a == 0 ? 0 : Written(a - 1, want).go(0, true).hits;
    return upto_b - below_a;
}
// [endregion]
