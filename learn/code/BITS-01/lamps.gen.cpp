#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3517 + 61);
    int n = 1 + rng() % 12, m = rng() % 10, mode = rng() % 3;
    printf("%d %d\n", n, m);
    while (m--) {
        int l = 1 + rng() % n, r = l + rng() % (n - l + 1);
        unsigned long long x = mode == 0 ? rng() % 4 : mode == 1 ? rng() % 16 : rng() % (1ULL << 30);
        printf("%d %d %llu\n", l, r, x);
    }
}
