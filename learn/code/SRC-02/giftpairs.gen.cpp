#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 5);
    int n = 1 + rng() % 12, mode = rng() % 3;
    printf("%d ", n);
    long long T = mode == 2 ? (long long)(rng() % 4000000001ULL) - 2000000000LL : (long long)(rng() % 21) - 8;
    printf("%lld\n", T);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 2 ? (long long)(rng() % 2000000001ULL) - 1000000000LL : (long long)(rng() % 15) - 7;
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
