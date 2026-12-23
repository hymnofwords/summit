#pragma once
#include <array>
#include <string>
#include <vector>

// [region table]
// ways[len][prev]: ways to write len more digits after digit prev, never repeating a
// neighbour. prev = 10 means "nothing written yet and no digit is forbidden".
inline std::vector<std::array<long long, 11>> neighbour_table(int max_len) {
    std::vector<std::array<long long, 11>> ways(max_len + 1);
    ways[0].fill(1);
    for (int len = 1; len <= max_len; ++len)
        for (int prev = 0; prev <= 10; ++prev) {
            long long total = 0;
            for (int d = 0; d <= 9; ++d)
                if (d != prev) total += ways[len - 1][d];
            ways[len][prev] = total;
        }
    return ways;
}
// [endregion]

// [region kth]
// The k-th smallest positive integer with no two equal neighbouring digits, 1 <= k <= 10^18.
inline std::string kth_number(long long k) {
    auto ways = neighbour_table(19);
    // Pick the length. There are ways[len-1][d] numbers with first digit d.
    for (int len = 1; len <= 19; ++len) {
        for (int first = 1; first <= 9; ++first) {
            long long block = ways[len - 1][first];
            if (k > block) { k -= block; continue; }  // skip the whole block
            std::string s(1, char('0' + first));
            int prev = first;
            for (int left = len - 1; left > 0; --left)
                for (int d = 0; d <= 9; ++d) {
                    if (d == prev) continue;
                    if (k > ways[left - 1][d]) { k -= ways[left - 1][d]; continue; }
                    s += char('0' + d);
                    prev = d;
                    break;
                }
            return s;
        }
    }
    return "";  // not reached for k <= 10^18
}
// [endregion]
