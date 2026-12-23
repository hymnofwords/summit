#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 179424673 + 8);
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) {
        int mode = rng() % 3;
        long long L = mode == 0 ? rng() % 40 : mode == 1 ? rng() % 2000 : rng() % 100000;
        long long a = mode == 0 ? rng() % 64 : (long long)(rng() % 1000000000000000001ULL);
        printf("%lld %lld\n", a, L);
    }
}
