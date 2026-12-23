#pragma once
#include <vector>
#include "digits.hpp"

// How many x in [0, n] are written with exactly k sevens. n >= 0, 0 <= k <= 19.
// [region state]
struct Sevens {
    std::vector<int> limit;  // digits of n
    int k;
    // memo[pos][used]: answer when the prefix is already below n; -1 = not computed yet
    std::vector<std::vector<long long>> memo;

    Sevens(long long n, int want)
        : limit(digits_of(n)), k(want),
          memo(limit.size(), std::vector<long long>(limit.size() + 1, -1)) {}

    // pos: next position to fill. used: sevens so far. tight: prefix equals n's prefix.
    long long go(int pos, int used, bool tight) {
        if (pos == (int)limit.size()) return used == k;  // one finished number
        if (!tight && memo[pos][used] != -1) return memo[pos][used];
        int top = tight ? limit[pos] : 9;  // largest digit allowed here
        long long total = 0;
        for (int d = 0; d <= top; ++d)
            total += go(pos + 1, used + (d == 7), tight && d == top);
        if (!tight) memo[pos][used] = total;  // only free states are reused
        return total;
    }
    long long count() { return go(0, 0, true); }
};
// [endregion]

// [region contest]
// Usage: count_sevens(n, k) = numbers in [0, n] with exactly k sevens.
inline long long count_sevens(long long n, int k) {
    auto a = digits_of(n);
    int len = (int)a.size(), used = 0;
    if (k > len) return 0;
    // way[r][j]: digit strings of length r with j sevens
    std::vector<std::vector<long long>> way(len + 1, std::vector<long long>(len + 1, 0));
    way[0][0] = 1;
    for (int r = 1; r <= len; ++r)
        for (int j = 0; j <= r; ++j)
            way[r][j] = 9 * way[r - 1][j] + (j ? way[r - 1][j - 1] : 0);
    long long total = 0;
    for (int i = 0; i < len; ++i) {
        for (int d = 0; d < a[i]; ++d) {  // drop below n at position i
            int need = k - used - (d == 7);
            if (need >= 0) total += way[len - 1 - i][need];
        }
        used += (a[i] == 7);
    }
    return total + (used == k);  // n itself
}
// [endregion]
