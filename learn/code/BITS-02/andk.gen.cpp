#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 122949823 + 7);
    int n = 1 + rng() % 9, k = 1 + rng() % n, mode = rng() % 3;
    printf("%d %d\n", n, k);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 0 ? rng() % 16 : mode == 1 ? rng() % 1024 : (long long)(rng() % (1ULL << 60));
        if (mode == 2 && rng() % 2) v |= (1LL << 59) | (1LL << 20);      // share a few high bits
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
