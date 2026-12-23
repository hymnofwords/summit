#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4241 + 99);
    int mode = rng() % 3, n = 1 + rng() % 10;
    long long range = mode == 0 ? 6 : mode == 1 ? 50 : 1000000000;
    int k = 1 + rng() % n;
    printf("%d %d\n", n, k);
    for (int i = 0; i < n; ++i) printf(i ? " %lld" : "%lld", (long long)(rng() % (range + 1)));
    printf("\n");
}
