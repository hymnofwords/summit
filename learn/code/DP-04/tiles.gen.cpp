#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int h = 1 + rng() % 5, w = 1 + rng() % 5;
    printf("%d %d\n", h, w);
    for (int r = 0; r < h; ++r) { for (int c = 0; c < w; ++c) putchar(rng() % 8 ? '.' : '#'); putchar('\n'); }
}
