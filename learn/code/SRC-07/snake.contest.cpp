// Longest snake walk, contest version: the grid is one 64-bit mask and the flood fill is done with shifts.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int h, w, best;
ull leftCol, rightCol;                 // bits of the first and the last column

// [region snippet]
// The cells reachable from the set "front" through cells of "free", by spreading one step at a time in all four directions.
ull spread(ull front, ull freeCells) {
    ull reach = 0;
    while (front) {
        reach |= front;
        ull next = ((front << 1) & ~leftCol) | ((front >> 1) & ~rightCol) | (front << w) | (front >> w);
        front = next & freeCells & ~reach;
    }
    return reach;
}

void walk(int cell, ull freeCells, int steps) {           // freeCells: open cells not yet on the walk
    best = max(best, steps);
    if (steps + popcount(spread(1ULL << cell, freeCells)) - 1 <= best) return;     // "- 1": the head is in the spread
    ull around = ((1ULL << cell) << 1 & ~leftCol) | ((1ULL << cell) >> 1 & ~rightCol) | (1ULL << cell) << w | (1ULL << cell) >> w;
    for (ull options = around & freeCells; options; options &= options - 1) {
        int next = countr_zero(options);
        walk(next, freeCells & ~(1ULL << next), steps + 1);
    }
}
// [endregion]

int main() {
    scanf("%d %d", &h, &w);
    ull freeCells = 0;
    int start = 0;
    for (int r = 0; r < h; ++r) {
        char line[16];
        scanf("%s", line);
        for (int c = 0; c < w; ++c) {
            if (line[c] != '#') freeCells |= 1ULL << (r * w + c);
            if (line[c] == 'S') start = r * w + c;
        }
        leftCol |= 1ULL << (r * w);
        rightCol |= 1ULL << (r * w + w - 1);
    }
    walk(start, freeCells & ~(1ULL << start), 0);
    printf("%d\n", best);
}
