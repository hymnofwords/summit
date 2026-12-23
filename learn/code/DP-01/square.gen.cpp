#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000063 + 74);
    int h = 1 + rng() % 7, w = 1 + rng() % 7, rock = 5 + rng() % 40;
    printf("%d %d\n", h, w);
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) putchar((int)(rng() % 100) < rock ? '#' : '.');
        putchar('\n');
    }
}
