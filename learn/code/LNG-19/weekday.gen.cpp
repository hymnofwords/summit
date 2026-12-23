#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8641 + 61);
    int q = 1 + rng() % 6;
    printf("%d\n", q);
    int len[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    while (q--) {
        int y = 1900 + rng() % 201, m = 1 + rng() % 12;
        int mode = rng() % 4;
        if (mode == 0) y = 1900 + (rng() % 2) * 200;
        if (mode == 1) y = 1900 + 4 * (rng() % 50);
        bool leap = y % 4 == 0 && (y % 100 != 0 || y % 400 == 0);
        int dim = len[m - 1] + (m == 2 && leap);
        int d = 1 + rng() % dim;
        if (mode == 2) { m = 2; d = 28 + (leap ? rng() % 2 : 0); }
        printf("%d %d %d\n", y, m, d);
    }
}
