#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 373587883 + 10);
    int mode = rng() % 3, n = 1 + rng() % 12;
    int lim = mode == 0 ? 4 : mode == 1 ? 100 : 1 << 30;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(rng() % lim), i + 1 < n ? ' ' : '\n');
}
