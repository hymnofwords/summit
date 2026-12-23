#include <bits/stdc++.h>
using namespace std;
// Largest all-free square in a random 400 x 400 grid as the share of rock grows.
int main() {
    mt19937_64 rng(3);
    int h = 400, w = 400;
    printf("| rock cells | free cells | side of the largest free square |\n|---:|---:|---:|\n");
    for (int rock : {1, 2, 5, 10, 20, 30, 50}) {
        vector<vector<int>> side(h, vector<int>(w, 0));
        int best = 0, free = 0;
        for (int r = 0; r < h; ++r) for (int c = 0; c < w; ++c) {
            if ((int)(rng() % 1000) < rock * 10) continue;
            ++free;
            side[r][c] = (r == 0 || c == 0) ? 1 : 1 + min({side[r - 1][c], side[r][c - 1], side[r - 1][c - 1]});
            best = max(best, side[r][c]);
        }
        printf("| %d%% | %d | %d |\n", rock, free, best);
    }
}
