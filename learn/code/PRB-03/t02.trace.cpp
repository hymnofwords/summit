#include <cstdio>
#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>
// Quickselect on nine numbers, looking for index 4 (the median), one row per pivot.
int main() {
    std::vector<int> a{31, 8, 47, 12, 25, 3, 40, 19, 36};
    std::mt19937 rng(5);
    int k = 4, lo = 0, hi = 8;
    std::printf("| Round | Live range | Pivot | Live values after the split | Next step |\n|---:|---|---:|---|---|\n");
    for (int round = 1; ; ++round) {
        int pivot = a[std::uniform_int_distribution<int>(lo, hi)(rng)];
        int less = lo, i = lo, greater = hi, from = lo, to = hi;
        while (i <= greater) {
            if (a[i] < pivot) std::swap(a[less++], a[i++]);
            else if (a[i] > pivot) std::swap(a[i], a[greater--]);
            else ++i;
        }
        std::string now;
        for (int j = from; j <= to; ++j) now += (j > from ? " " : "") + std::to_string(a[j]);
        std::printf("| %d | [%d, %d] | %d | %s | ", round, from, to, pivot, now.c_str());
        if (k < less) { hi = less - 1; std::printf("index %d is left of the pivot: keep [%d, %d] |\n", k, lo, hi); }
        else if (k > greater) { lo = greater + 1; std::printf("index %d is right of the pivot: keep [%d, %d] |\n", k, lo, hi); }
        else { std::printf("index %d holds the pivot: answer %d |\n", k, pivot); break; }
    }
    // The wrong shuffle: swap each position with ANY position. Count every run for 3 items.
    std::map<std::string, int> wrong, right;
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y)
            for (int z = 0; z < 3; ++z) {
                std::string s = "ABC";
                std::swap(s[0], s[x]);
                std::swap(s[1], s[y]);
                std::swap(s[2], s[z]);
                ++wrong[s];
            }
    for (int y = 0; y < 3; ++y)
        for (int z = 0; z < 2; ++z) {
            std::string s = "ABC";
            std::swap(s[2], s[y]);
            std::swap(s[1], s[z]);
            ++right[s];
        }
    std::printf("\n| Order | Swap with any position (27 runs) | Swap with a position up to i (6 runs) |\n|---|---:|---:|\n");
    for (auto [s, c] : wrong) std::printf("| %s | %d | %d |\n", s.c_str(), c, right[s]);
}
