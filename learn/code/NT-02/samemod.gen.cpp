#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9719 + 31);
    int mode = rng() % 4, n = 1 + rng() % 7;
    long long m = 1 + rng() % 12, base = (long long)(rng() % 41) - 20;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = base + m * ((long long)(rng() % 21) - 10);            // a hidden common remainder
        else if (mode == 1) v = (long long)(rng() % 41) - 20;
        else if (mode == 2) v = base;                                          // all equal
        else v = 1000000000LL - (rng() % 3) * 123456 * m;                    // big values with a common gap
        printf(i ? " %lld" : "%lld", v);
    }
    printf("\n");
}
