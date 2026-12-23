#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

using Word = std::uint64_t;

// [region reach]
// next[v] lists the targets of the edges out of v; every edge goes from a lower
// number to a higher one. Returns, for each v, how many vertices v reaches.
// `words` is the width of one band: 64 * words target vertices at a time.
inline std::vector<int> reach_counts(const std::vector<std::vector<int>>& next, int words) {
    int n = int(next.size()), band = 64 * words;
    std::vector<int> total(n, 0);
    std::vector<Word> row;
    for (int low = 0; low < n; low += band) {
        int high = std::min(n, low + band);      // this phase: targets low .. high-1
        row.assign(std::size_t(high) * words, 0);
        for (int v = high - 1; v >= 0; --v) {    // v >= high cannot reach the band
            Word* mine = row.data() + std::size_t(v) * words;
            if (v >= low) mine[(v - low) / 64] |= Word{1} << ((v - low) % 64);
            for (int u : next[v]) {
                if (u >= high) continue;         // its row for this band is empty
                const Word* theirs = row.data() + std::size_t(u) * words;
                for (int w = 0; w < words; ++w) mine[w] |= theirs[w];
            }
            for (int w = 0; w < words; ++w) total[v] += std::popcount(mine[w]);
        }
    }
    return total;
}
// [endregion]
