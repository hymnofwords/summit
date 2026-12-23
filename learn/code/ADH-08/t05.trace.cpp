#include <cstdio>
#include <set>
#include <queue>
#include <string>
#include "slide.hpp"
int main() {
    std::vector<int> b{4, 1, 3, 2, 0, 5};
    std::printf("| Cell | 1 | 2 | 3 | 4 | 5 | 6 |\n|---|---|---|---|---|---|---|\n| Tile there (0 = gap) |");
    for (int x : b) std::printf(" %d |", x);
    std::printf("\n| Cell it belongs in |");
    for (int x : b) std::printf(" %d |", x == 0 ? 6 : x);
    std::printf("\n\n");
    std::vector<char> seen(6, 0);
    int circles = 0;
    for (int i = 0; i < 6; ++i) {
        if (seen[i]) continue;
        ++circles;
        std::printf("- Circle %d:", circles);
        for (int j = i; !seen[j]; j = (b[j] == 0 ? 5 : b[j] - 1)) { seen[j] = 1; std::printf(" cell %d", j + 1); }
        std::printf("\n");
    }
    std::printf("\nSix cells in %d circles, so the arrangement is %s (%d swaps sort it). The gap is in row 2, column 2, one step from home. ",
                circles, (6 - circles) % 2 ? "odd" : "even", 6 - circles);
    std::printf("`solvable` says %s.\n", solvable(2, 3, b) ? "YES" : "NO");
}
