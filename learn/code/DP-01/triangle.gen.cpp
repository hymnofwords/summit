#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000033 + 62);
    int n = 1 + rng() % 9, mode = rng() % 3;
    printf("%d\n", n);
    for (int r = 1; r <= n; ++r)
        for (int c = 0; c < r; ++c) {
            int v = mode == 0 ? (int)(rng() % 10) : mode == 1 ? -(int)(rng() % 10) : (int)(rng() % 19) - 9;
            printf("%d%c", v, c + 1 < r ? ' ' : '\n');
        }
}
