#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 14);
    int n = 2 + rng() % 6, m = rng() % 11;
    bool big = rng() % 4 == 0;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int a = 1 + rng() % n, b = 1 + rng() % n;
        long long c = big ? 1000000000 - (long long)(rng() % 4) : 1 + (long long)(rng() % 9);
        printf("%d %d %lld\n", a, b, c);
    }
}
