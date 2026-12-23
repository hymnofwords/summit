#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5303 + 11);
    int mode = rng() % 3, n = 1 + rng() % 8, m = 1 + rng() % 8, q = rng() % (mode == 0 ? 3 : 9);
    int t = 1 + rng() % (mode == 2 ? 6 : 3);
    printf("%d %d %d %d\n", n, m, q, t);
    for (int i = 0; i < q; ++i) {
        int r1 = 1 + rng() % n, r2 = 1 + rng() % n, c1 = 1 + rng() % m, c2 = 1 + rng() % m;
        if (r1 > r2) swap(r1, r2);
        if (c1 > c2) swap(c1, c2);
        if (mode == 1 && rng() % 2) { r1 = 1; r2 = n; }            // some sheets cover whole rows
        printf("%d %d %d %d\n", r1, c1, r2, c2);
    }
}
