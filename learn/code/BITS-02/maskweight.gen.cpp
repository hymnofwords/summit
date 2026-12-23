#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 86028121 + 6);
    int mode = rng() % 3;
    int n = mode == 0 ? 1 + rng() % 6 : mode == 1 ? 1 + rng() % 20 : 21 + rng() % 20;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", 1 + (int)(rng() % 1000000000), i + 1 < n ? ' ' : '\n');
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) printf("%llu\n", rng() % (1ULL << n));
}
