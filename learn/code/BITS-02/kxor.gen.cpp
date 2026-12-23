#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 275604541 + 9);
    int mode = rng() % 3, n = 1 + rng() % 12;
    int lim = mode == 0 ? 4 : mode == 1 ? 16 : 1 << 30;
    int K = rng() % lim;
    if (rng() % 4 == 0) K = 0;
    printf("%d %d\n", n, K);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(rng() % lim), i + 1 < n ? ' ' : '\n');
}
