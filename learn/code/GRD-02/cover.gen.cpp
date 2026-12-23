#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 11);
    int n = 1 + rng() % 9, mode = rng() % 3;
    long long L = mode == 0 ? rng() % 9 : mode == 1 ? rng() % 21 : 1000000000 - rng() % 5;
    long long hi = mode == 0 ? 10 : mode == 1 ? 24 : 1000000000;
    printf("%lld %d\n", L, n);
    for (int i = 0; i < n; ++i) {
        long long a = rng() % (hi + 1), len = mode == 2 ? rng() % (hi / 3 + 1) : rng() % 8;
        long long b = min(hi, a + len);
        printf("%lld %lld\n", a, b);
    }
}
