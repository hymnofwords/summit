#include <bits/stdc++.h>
using namespace std;

int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 15485863 + 5);
    int mode = rng() % 3;
    long long limit = mode == 0 ? (long long)(rng() % 20) : mode == 1 ? (long long)(rng() % 1000 + 1) : 1000000000000000000LL - (long long)(rng() % 5);
    long long start = limit == 0 ? 0 : (long long)(rng() % (limit + 1));
    int q = rng() % 8 + 1;
    printf("%lld %lld %d\n", limit, start, q);
    for (int i = 0; i < q; ++i) {
        int kind = rng() % 3;
        long long cap = mode == 2 ? 1000000000000000000LL : 30;
        long long x = (long long)(rng() % (cap + 1));
        if (mode == 2 && rng() % 2) x = (long long)(rng() % 10);
        printf("%c %lld\n", "+-*"[kind], x);
    }
}
