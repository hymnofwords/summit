// For every vertex of a DAG (edges go upward), count the red vertices it reaches.
#include <algorithm>
#include <bit>
#include <cstdint>
#include <iostream>
#include <vector>
using Word = std::uint64_t;
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<int> red(k), column(n, -1);
    for (int& v : red) std::cin >> v, --v;
    std::sort(red.begin(), red.end());
    for (int i = 0; i < k; ++i) column[red[i]] = i;
    std::vector<std::vector<int>> next(n);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        next[u - 1].push_back(v - 1);
    }
    const int words = 32, band = 64 * words;
    std::vector<int> total(n, 0);
    std::vector<Word> row;
    for (int low = 0; low < k; low += band) {
        int high = red[std::min(k, low + band) - 1] + 1;   // no vertex from here on reaches the band
        row.assign(std::size_t(high) * words, 0);
        for (int v = high - 1; v >= 0; --v) {
            Word* mine = row.data() + std::size_t(v) * words;
            int c = column[v] - low;
            if (c >= 0 && c < band) mine[c / 64] |= Word{1} << (c % 64);
            for (int u : next[v])
                if (u < high)
                    for (int w = 0; w < words; ++w) mine[w] |= row[std::size_t(u) * words + w];
            for (int w = 0; w < words; ++w) total[v] += std::popcount(mine[w]);
        }
    }
    for (int x : total) std::cout << x << ' ';
    std::cout << '\n';
}
