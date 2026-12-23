#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 49979687 + 5);
    int n = 1 + rng() % 10;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        int mode = rng() % 4;
        if (mode == 0) v = 1 + rng() % 40;
        else if (mode == 1) v = 1LL << (rng() % 59);
        else if (mode == 2) { int a = rng() % 59, b = rng() % 59; v = (1LL << a) | (1LL << b); }
        else v = 1 + (long long)(rng() % 1000000000000000000ULL);
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
