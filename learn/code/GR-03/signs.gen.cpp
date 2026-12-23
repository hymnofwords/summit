#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000039 + 203);
    int h = 1 + rng() % 6, w = 1 + rng() % 6, mode = rng() % 3;
    printf("%d %d\n", h, w);
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) putchar(mode == 0 ? "UDLR"[rng() % 4] : mode == 1 ? "RRRD"[rng() % 4] : "LRUDR"[rng() % 5]);
        putchar('\n');
    }
}
