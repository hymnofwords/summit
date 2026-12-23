#include <cstdio>
#include "lanterns.hpp"
int main() {
    std::vector<double> p{0.5, 0.5, 0.5};
    std::printf("| Lit pattern (1 = lit) | Block starts at 0 | at 1 | at 2 | Blocks |\n|---|---:|---:|---:|---:|\n");
    int column[3] = {0, 0, 0}, total = 0;
    for (int mask = 0; mask < 8; ++mask) {
        int b[3] = {(mask >> 2) & 1, (mask >> 1) & 1, mask & 1}, before = 0, row = 0;
        std::printf("| %d%d%d |", b[0], b[1], b[2]);
        for (int i = 0; i < 3; ++i) {
            int start = b[i] && !before;
            column[i] += start;
            row += start;
            before = b[i];
            std::printf(" %d |", start);
        }
        total += row;
        std::printf(" %d |\n", row);
    }
    std::printf("| **sum over 8 patterns** | %d | %d | %d | %d |\n", column[0], column[1], column[2], total);
    std::printf("\nAverage number of blocks: %d/8 = %g. The function prints %g.\n", total, total / 8.0, expected_blocks(p));
}
