#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2749 + 3);
    int mode = rng() % 3;
    int n = 1 + rng() % 8, m = 1 + rng() % 8;
    int density = mode == 0 ? 15 : mode == 1 ? 40 : 80;   // percent of cells with a flower
    int T = 1 + rng() % (mode == 2 ? 14 : 8);
    printf("%d %d %d\n", n, m, T);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) putchar((int)(rng() % 100) < density ? '1' : '0');
        putchar('\n');
    }
}
