#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 32452843 + 4);
    int n = 1 + rng() % 10, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 0 ? rng() % 8 : mode == 1 ? rng() % 1000 : (long long)(rng() % 1000000000000000001ULL);
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
