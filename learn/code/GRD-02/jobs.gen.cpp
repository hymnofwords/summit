#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4001 + 29);
    int n = 1 + rng() % 10, mode = rng() % 3;
    long long dmax = mode == 0 ? 3 : mode == 1 ? 6 : 1000000000, pmax = mode == 2 ? 1000000000 : 9;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld %lld\n", 1 + (long long)(rng() % dmax), 1 + (long long)(rng() % pmax));
}
