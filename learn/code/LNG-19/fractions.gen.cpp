#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8861 + 71);
    int q = 1 + rng() % 6;
    printf("%d\n", q);
    const ull M = 1000000000000000000ULL;
    while (q--) {
        ull a, b, c, d;
        int mode = rng() % 5;
        if (mode == 0) { a = rng() % 6; b = 1 + rng() % 6; c = rng() % 6; d = 1 + rng() % 6; }
        else if (mode == 1) { a = rng() % (M + 1); b = 1 + rng() % M; c = rng() % (M + 1); d = 1 + rng() % M; }
        else if (mode == 2) { ull k = 1 + rng() % 1000; a = M - rng() % 3; b = M - rng() % 3; c = a; d = b; (void)k; }
        else if (mode == 3) { ull g = 1 + rng() % 1000; a = g * (1 + rng() % 1000); b = g * (1 + rng() % 1000); c = a / g; d = b / g; if (!d) d = 1; if (rng() % 2) { c = a; d = b; } }
        else { a = M; b = M - 1; c = M - 1; d = M - 2; }
        printf("%llu %llu %llu %llu\n", a, b, c, d);
    }
}
