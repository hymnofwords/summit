#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6521 + 37);
    int mode = rng() % 3, n = 1 + rng() % 10;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = 1 + rng() % 30;
        else if (mode == 1) { long long s = (long long[]){2, 3, 5, 6, 7, 10}[rng() % 6], k = 1 + rng() % 40; v = s * k * k; }
        else { long long s = 1 + rng() % 90, k = 1 + rng() % 60; v = min(10000000LL, s * k * k); }
        printf(i ? " %lld" : "%lld", v);
    }
    printf("\n");
}
