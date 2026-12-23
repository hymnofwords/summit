#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000051 + 26);
    int h = 1 + rng() % 8, w = 1 + rng() % 8, pct = rng() % 101;
    printf("%d %d\n", h, w);
    for (int r = 0; r < h; ++r) { for (int c = 0; c < w; ++c) putchar((int)(rng() % 100) < pct ? '.' : '#'); putchar('\n'); }
}
