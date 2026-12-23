#include <bits/stdc++.h>
using namespace std;

int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 104729 + 3);
    int n = rng() % 8 + 1;
    long long k = rng() % 2 ? (long long)(rng() % 4 + 1) : (long long)(rng() % 1000000000 + 1);
    int range = rng() % 2 ? 6 : 1000000000;
    printf("%lld %d\n", k, n);
    for (int i = 0; i < n; ++i) {
        long long x = (long long)(rng() % (2 * range + 1)) - range;
        if (rng() % 3 == 0) x = (long long)(rng() % 5 - 2) * k;       // plenty of multiples, zero and negatives
        if (x > 1000000000) x = 1000000000;
        if (x < -1000000000) x = -1000000000;
        printf("%lld%c", x, i + 1 < n ? ' ' : '\n');
    }
}
