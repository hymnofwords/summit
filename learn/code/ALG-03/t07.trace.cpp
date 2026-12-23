#include "mobius.hpp"
#include "trace.hpp"
int main() {
    std::vector<int> items{1, 2, 3, 1};
    std::vector<long long> inside(4, 0);
    for (int x : items) ++inside[x];
    auto exact = inside;
    subset_sums(inside);
    std::vector<long long> fit(4);
    for (int m = 0; m < 4; ++m) fit[m] = (1LL << inside[m]) - 1;
    auto first = fit;
    for (int m = 0; m < 4; ++m)
        if (m & 1) first[m] -= fit[m ^ 1];
    auto ways = groups_by_union(2, items);
    std::printf("| Mask | Items equal to it | Items inside it | Groups with union inside | After undoing bit 0 | Union exactly |\n|---|---:|---:|---:|---:|---:|\n");
    for (int m = 0; m < 4; ++m)
        std::printf("| %s | %lld | %lld | %lld | %lld | %lld |\n", bits(m, 2).c_str(), exact[m], inside[m], fit[m], first[m], ways[m]);
}
