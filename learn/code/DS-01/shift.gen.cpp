#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 11);
    int n = 1 + rng() % 14;
    int mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = (long long)(rng() % 7) - 3;
        else if (mode == 1) v = (long long)(rng() % 3) + i;                 // many equal keys
        else v = (long long)(rng() % 2000000001ULL) - 1000000000LL;
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
