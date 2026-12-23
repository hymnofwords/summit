#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 3);
    int n = 1 + rng() % 8, mode = rng() % 4;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = rng() % 10;
        else if (mode == 1) v = 1000000000 + (long long)(rng() % 15) - 3;      // right around the modulus
        else if (mode == 2) v = (long long)(rng() % 1000000000000000001ULL);
        else v = (rng() % 2) ? 1000000000000000000LL - (long long)(rng() % 4) : (long long)(rng() % 3);
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
