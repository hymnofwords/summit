#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 86028121 + 4);
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) {
        int mode = rng() % 4;
        ull x = mode == 0 ? rng() % 6 : mode == 1 ? rng() % 1000000007 : rng() % 1000000000000000001ULL;
        ull n = 1 + (mode == 3 ? rng() % 5000 : rng() % 40);
        ull m = mode == 0 ? 1 + rng() % 10 : mode == 1 ? 1000000007 : 1 + rng() % 1000000000;
        if (rng() % 8 == 0) x = 1;
        if (rng() % 8 == 0) x = 0;
        printf("%llu %llu %llu\n", x, n, m);
    }
}
