#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 29);
    int n = 3 + rng() % 9, mode = rng() % 3;
    long long S = mode == 2 ? (long long)(rng() % 6000000001ULL) - 3000000000LL : (long long)(rng() % 25) - 10;
    printf("%d %lld\n", n, S);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 2 ? (long long)(rng() % 2000000001ULL) - 1000000000LL : (long long)(rng() % 13) - 6;
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
