#include <cstdio>
#include <string>
#include <utility>
#include <vector>
#include "lasvegas.hpp"
int main() {
    // every colouring of a five-town ring road
    std::vector<std::pair<int, int>> e{{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}};
    int count[6] = {};
    for (int m = 0; m < 32; ++m) {
        int across = 0;
        for (auto [u, v] : e) across += ((m >> u) & 1) != ((m >> v) & 1);
        ++count[across];
    }
    int good = 0, total = 0;
    std::printf("| Roads joining two colours | Colourings out of 32 | Accept? |\n|---:|---:|---|\n");
    for (int c = 0; c <= 5; ++c) {
        if (!count[c]) continue;
        bool ok = 2 * c >= 5;
        good += ok ? count[c] : 0;
        total += c * count[c];
        std::printf("| %d | %d | %s |\n", c, count[c], ok ? "yes" : "no");
    }
    std::printf("\nAverage %d/32 = %.2f. Success chance %d/32 = %.4f, so %.2f attempts on average.\n", total, total / 32.0, good, good / 32.0, 32.0 / good);
    std::printf("\n| Bits drawn | Value | Fair die result |\n|---|---:|---|\n");
    for (int y = 0; y < 8; ++y)
        std::printf("| %d%d%d | %d | %s |\n", y >> 2 & 1, y >> 1 & 1, y & 1, y, y < 6 ? std::to_string(y + 1).c_str() : "reject, draw again");
}
