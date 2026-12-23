#include <cstdio>
#include "polya.hpp"
int main() {
    std::vector<Perm> group = turns_and_flips(6, true);
    std::printf("| Move | New place of beads 0..5 | Loop lengths | Fixed strings with 3 gold |\n|---:|---|---|---:|\n");
    long long total = 0;
    int row = 0;
    for (const Perm& g : group) {
        std::vector<int> len = loop_lengths(g);
        std::vector<long long> poly(7, 0);
        poly[0] = 1;
        for (int l : len)
            for (int r = 6; r >= l; --r) poly[r] += poly[r - l];
        total += poly[3];
        std::printf("| %d | ", ++row);
        for (int x : g) std::printf("%d", x);
        std::printf(" | ");
        for (std::size_t i = 0; i < len.size(); ++i) std::printf("%s%d", i ? "+" : "", len[i]);
        std::printf(" | %lld |\n", poly[3]);
    }
    std::printf("\nTotal ticks %lld, moves %zu, different bracelets %lld.\n", total, group.size(), total / static_cast<long long>(group.size()));
}
