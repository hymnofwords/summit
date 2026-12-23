#include <cstdio>
#include "xor.hpp"
int main() {
    // v1^v2 = 5, v1^v3 = 6, v1^v4 = 5, v4^v5 = 2
    std::vector<int> diff{0, 5, 6, 5, 7};
    std::printf("| Vertex | XOR with v1 | bit 2 | bit 1 | bit 0 |\n|---|---:|---:|---:|---:|\n");
    for (int v = 0; v < 5; ++v)
        std::printf("| v%d | %d | %d | %d | %d |\n", v + 1, diff[v], diff[v] >> 2 & 1, diff[v] >> 1 & 1, diff[v] & 1);
    std::printf("| **ones** | | ");
    int choose = 0;
    long long total = 0;
    for (int bit = 2; bit >= 0; --bit) {
        int ones = 0;
        for (int d : diff) ones += d >> bit & 1;
        std::printf("%d | ", ones);
        if (ones > 5 - ones) choose |= 1 << bit;
    }
    std::printf("\n\nSetting v1 = %d gives the values", choose);
    for (int d : diff) { std::printf(" %d", d ^ choose); total += d ^ choose; }
    std::vector<std::vector<Clue>> g(5);
    int clue[4][3] = {{0, 1, 5}, {0, 2, 6}, {0, 3, 5}, {3, 4, 2}};
    for (auto& c : clue) { g[c[0]].push_back({c[1], c[2]}); g[c[1]].push_back({c[0], c[2]}); }
    std::printf(", total %lld. `smallest_total` returns %lld.\n", total, smallest_total(g));
}
