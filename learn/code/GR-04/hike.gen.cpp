#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 302);
    int h = 1 + rng() % 6, w = 1 + rng() % 6, mode = rng() % 3;
    printf("%d %d\n", h, w);
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) putchar('1' + (mode == 0 ? rng() % 9 : mode == 1 ? (rng() % 4 == 0 ? 8 : 0) + rng() % 2 : (rng() % 2 ? 0 : 8)));
        putchar('\n');
    }
}
