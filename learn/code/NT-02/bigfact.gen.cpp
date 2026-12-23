#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6067 + 41);
    int mode = rng() % 3, q = 1 + rng() % 4;
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) {
        long long x;
        if (mode == 0) x = 2 + rng() % 200;
        else if (mode == 1) x = 2 + rng() % 1000000;
        else x = 2 + rng() % 1000000000000LL;
        if (mode == 2 && rng() % 3 == 0) { long long p = 999983, r = 1 + rng() % 1000; x = p * r; }   // a big prime times a small number
        printf("%lld\n", x);
    }
}
