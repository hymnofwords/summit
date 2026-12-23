#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000057 + 206);
    int h = 1 + rng() % 6, w = 1 + rng() % 6, k = rng() % 4, wall = 10 + rng() % 60;
    printf("%d %d %d\n", h, w, k);
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) putchar(((r == 0 && c == 0) || (r == h - 1 && c == w - 1)) ? '.' : (int)(rng() % 100) < wall ? '#' : '.');
        putchar('\n');
    }
}
