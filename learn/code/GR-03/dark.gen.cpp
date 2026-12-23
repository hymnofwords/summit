#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 201);
    int h = 1 + rng() % 6, w = 1 + rng() % 6, wall = rng() % 50, lamp = rng() % 25;
    printf("%d %d\n", h, w);
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            int x = rng() % 100;
            putchar(x < wall ? '#' : x < wall + lamp ? 'L' : '.');
        }
        putchar('\n');
    }
}
