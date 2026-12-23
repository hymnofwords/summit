#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 703710677 + 7);
    int n = 1 + rng() % 9, K = 1 + rng() % n, mode = rng() % 3;
    printf("%d %d\n", n, K);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 0 ? (long long)(rng() % 11) - 3 : mode == 1 ? (long long)(rng() % 21) - 10 + 1000000007 : (long long)(rng() % 2000000000000000001ULL) - 1000000000000000000LL;
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
