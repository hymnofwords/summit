#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000061 + 73);
    int h = 1 + rng() % 5, w = 1 + rng() % 5, mode = rng() % 3;
    printf("%d %d\n", h, w);
    for (int r = 0; r < h; ++r)
        for (int c = 0; c < w; ++c) {
            int v = mode == 0 ? (int)(rng() % 10) : mode == 1 ? -(int)(rng() % 10) : (int)(rng() % 19) - 9;
            printf("%d%c", v, c + 1 < w ? ' ' : '\n');
        }
}
