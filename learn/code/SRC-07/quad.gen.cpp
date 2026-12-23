#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 573259391 + 11);
    int n = 1 + rng() % 8, mode = rng() % 3;
    long long hi = mode == 0 ? 2 : mode == 1 ? 6 : 1000000000;
    printf("%d\n", n);
    for (int r = 0; r < 4; ++r)
        for (int i = 0; i < n; ++i) printf("%lld%c", (long long)(rng() % (2 * hi + 1)) - hi, i + 1 < n ? ' ' : '\n');
}
