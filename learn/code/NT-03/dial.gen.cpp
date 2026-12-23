#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1299709 + 5);
    int mode = rng() % 4, n = 1 + rng() % 8;
    long long m = mode == 0 ? 1 + rng() % 10 : mode == 1 ? 360 : mode == 2 ? 1000000000 : 1 + rng() % 1000000000;
    printf("%lld %d\n", m, n);
    for (int i = 0; i < n; ++i) {
        long long t = mode <= 1 ? (long long)(rng() % 41) - 20 : (long long)(rng() % 2000000000000000001ULL) - 1000000000000000000LL;
        if (rng() % 5 == 0) t = (rng() % 2 ? 1 : -1) * (long long)m * (long long)(rng() % 5);   // whole laps
        printf("%lld%c", t, i + 1 < n ? ' ' : '\n');
    }
}
