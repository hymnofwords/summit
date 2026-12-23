#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000133 + 31);
    int n = 1 + rng() % 9, m = rng() % 9, bip = rng() % 2;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int a = 1 + (int)(rng() % n), b = 1 + (int)(rng() % n);
        if (bip && n > 1) { a = 1 + 2 * (int)(rng() % ((n + 1) / 2)); b = 2 + 2 * (int)(rng() % (n / 2)); if (rng() % 2) swap(a, b); }
        printf("%d %d\n", a, b);
    }
}
