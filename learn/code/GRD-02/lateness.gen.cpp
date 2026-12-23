#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 3);
    int n = 1 + rng() % 7, mode = rng() % 3;
    long long tmax = mode == 0 ? 3 : mode == 1 ? 9 : 1000000000, dmax = mode == 0 ? 8 : mode == 1 ? 30 : 4000000000LL;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld %lld\n", 1 + (long long)(rng() % tmax), (long long)(rng() % (dmax + 1)));
}
