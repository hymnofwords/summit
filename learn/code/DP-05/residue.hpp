#pragma once
#include <string>
#include <vector>

// Among x in [0, n] whose digit sum is r modulo D: how many, and the sum of the x.
// n is a digit string (it may be thousands of digits long). Both answers are modulo MOD.
constexpr long long MOD = 1'000'000'007;
struct Pair { long long count = 0, total = 0; };

// [region memo]
struct Residue {
    std::string limit;
    int D, r;
    std::vector<long long> power;               // power[i] = 10^i mod MOD
    std::vector<std::vector<Pair>> memo;        // [pos][rem], free states
    std::vector<std::vector<char>> done;

    Residue(std::string n, int mod, int want)
        : limit(n), D(mod), r(want), power(n.size() + 1, 1),
          memo(n.size(), std::vector<Pair>(mod)), done(n.size(), std::vector<char>(mod, 0)) {
        for (std::size_t i = 1; i <= n.size(); ++i) power[i] = power[i - 1] * 10 % MOD;
    }

    // rem: digit sum so far, modulo D. total: sum of the *suffixes* from pos.
    Pair go(int pos, int rem, bool tight) {
        int len = (int)limit.size();
        if (pos == len) return {rem == r, 0};
        if (!tight && done[pos][rem]) return memo[pos][rem];
        int top = tight ? limit[pos] - '0' : 9;
        Pair all;
        for (int d = 0; d <= top; ++d) {
            Pair rest = go(pos + 1, (rem + d) % D, tight && d == top);
            all.count = (all.count + rest.count) % MOD;
            // digit d sits len-1-pos places from the right, once per completion
            all.total = (all.total + rest.total + d * power[len - 1 - pos] % MOD * rest.count) % MOD;
        }
        if (!tight) { memo[pos][rem] = all; done[pos][rem] = 1; }
        return all;
    }
};
// [endregion]

// [region forward]
// Usage: residue_forward(n, D, r). Left to right, keeping only the free prefixes.
inline Pair residue_forward(const std::string& n, int D, int r) {
    std::vector<Pair> now(D), next(D);  // free[rem]: prefixes already below n
    int tight_rem = 0;                  // the one prefix that equals n's prefix
    long long tight_value = 0;
    for (char c : n) {
        int top = c - '0';
        next.assign(D, Pair{});
        auto add = [&](int rem, long long cnt, long long sum, int d) {
            Pair& to = next[(rem + d) % D];
            to.count = (to.count + cnt) % MOD;
            to.total = (to.total + sum * 10 + d * cnt) % MOD;  // append digit d
        };
        for (int rem = 0; rem < D; ++rem)
            for (int d = 0; d <= 9; ++d) add(rem, now[rem].count, now[rem].total, d);
        for (int d = 0; d < top; ++d) add(tight_rem, 1, tight_value, d);  // tight drops down
        now.swap(next);
        tight_rem = (tight_rem + top) % D;
        tight_value = (tight_value * 10 + top) % MOD;
    }
    Pair answer = now[r];
    if (tight_rem == r) {  // n itself
        answer.count = (answer.count + 1) % MOD;
        answer.total = (answer.total + tight_value) % MOD;
    }
    return answer;
}
// [endregion]
