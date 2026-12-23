#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8209 + 43);
    int n = 1 + rng() % 12, mode = rng() % 3;
    long long lo, hi;
    if (mode == 0) { lo = (long long)(rng() % 7) - 3; hi = lo + rng() % 5; }
    else if (mode == 1) { lo = -1000000000 + rng() % 5; hi = 1000000000 - rng() % 5; }
    else { lo = hi = (long long)(rng() % 11) - 5; }
    printf("%d %lld %lld\n", n, lo, hi);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 1 ? (long long)(rng() % 2000000001) - 1000000000 : (long long)(rng() % 15) - 7;
        printf("%lld%c", v, i + 1 == n ? '\n' : ' ');
    }
}
