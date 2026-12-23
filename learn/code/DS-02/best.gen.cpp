#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8081 + 23);
    int n = 1 + rng() % 12;
    int mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 0 ? (long long)(rng() % 21) - 10 : mode == 1 ? -(long long)(rng() % 6) - (rng() % 4 == 0 ? -8 : 0) : (long long)(rng() % 2000000001ULL) - 1000000000LL;
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
