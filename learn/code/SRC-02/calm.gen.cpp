#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4001 + 11);
    int n = 1 + rng() % 14, mode = rng() % 3;
    long long D = mode == 2 ? (long long)(rng() % 3000000000ULL) : (long long)(rng() % 6);
    printf("%d %lld\n", n, D);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 2 ? (long long)(rng() % 2000000001ULL) - 1000000000LL : (long long)(rng() % 12) - 5;
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
