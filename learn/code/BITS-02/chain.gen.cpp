#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 1);
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) {
        int mode = rng() % 3;
        long long n = mode == 0 ? 1 + rng() % 40 : mode == 1 ? 1 + rng() % 100000 : 1 + (long long)(rng() % 1000000000000000000ULL);
        long long i = 1 + rng() % n;
        if (rng() % 6 == 0) i = n;
        if (rng() % 6 == 0) i = 1;
        printf("%lld %lld\n", i, n);
    }
}
