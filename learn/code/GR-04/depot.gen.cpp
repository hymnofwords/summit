#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 301);
    int n = 1 + rng() % 8, m = rng() % 15;
    bool big = rng() % 4 == 0;
    printf("%d %d\n", n, n == 1 ? 0 : m);
    if (n == 1) return 0;
    for (int i = 0; i < m; ++i) {
        int u = 1 + rng() % n, v = 1 + rng() % n;
        long long w = big ? 1000000000 - (long long)(rng() % 5) : 1 + (long long)(rng() % 9);
        printf("%d %d %lld\n", u, v, w);
    }
}
