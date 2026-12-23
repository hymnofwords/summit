#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7933 + 41);
    int n = 1 + rng() % 10, k = rng() % (n + 1), mode = rng() % 3;
    long long hi = mode == 0 ? 3 : mode == 1 ? 20 : 1000000000;
    printf("%d %d\n", n, k);
    for (int pass = 0; pass < 2; ++pass)
        for (int i = 0; i < n; ++i) printf("%lld%c", 1 + (long long)(rng() % hi), i + 1 == n ? '\n' : ' ');
}
