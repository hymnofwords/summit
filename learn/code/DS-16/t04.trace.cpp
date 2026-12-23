#include <cstdio>
#include <string>
#include "grid.hpp"
static std::string show(const Row& r, int width) {
    std::string s;
    for (int c = 0; c < width; ++c) s += r[c] ? "1 " : "0 ";
    return s;
}
int main() {
    std::vector<std::string> grid{"##.##.", "#.##..", ".#.###"}, stamp{"##", "#."};
    std::vector<Row> black = pack(grid);
    Row alive;
    for (int c = 0; c < 5; ++c) alive[c] = 1;
    std::printf("| Step | Row used | Shift | alive, start columns 0 to 5 |\n|---|---|---:|---|\n");
    std::printf("| start | none | - | %s|\n", show(alive, 6).c_str());
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) {
            char want = stamp[i][j];
            if (want == '#') alive &= black[i] >> j;
            else alive &= ~black[i] >> j;
            std::printf("| stamp cell (%d,%d) wants %c | grid row %d%s | %d | %s|\n", i, j, want, i, want == '.' ? " flipped" : "", j, show(alive, 6).c_str());
        }
    std::printf("\nStamp fits at top row 0 in %zu places.\n", alive.count());
    std::printf("\nSquare corners for rows 0 and 2 (distance 2):\n\n| Line | Columns 0 to 5 |\n|---|---|\n");
    Row both = black[0] & black[2];
    std::printf("| row 0 | %s|\n| row 2 | %s|\n| both | %s|\n| both shifted by 2 | %s|\n| both AND shifted | %s|\n",
                show(black[0], 6).c_str(), show(black[2], 6).c_str(), show(both, 6).c_str(), show(both >> 2, 6).c_str(), show(both & (both >> 2), 6).c_str());
    std::printf("\nSquares with side 2 on rows 0 and 2: %zu.\n", (both & (both >> 2)).count());
}
