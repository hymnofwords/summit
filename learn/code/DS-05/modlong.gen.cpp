#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3877 + 5);
    int mode = rng() % 3, n = 1 + rng() % 12;
    long long m = mode == 0 ? 1 + rng() % 4 : mode == 1 ? 1 + rng() % 12 : 1 + rng() % 1000000000;
    long long span = mode == 2 ? 1000000000 : 20;
    printf("%d %lld\n", n, m);
    for (int i = 0; i < n; ++i) printf(i ? " %lld" : "%lld", (long long)(rng() % (2 * span + 1)) - span);
    printf("\n");
}
