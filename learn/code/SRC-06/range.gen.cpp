#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6143 + 29);
    int mode = rng() % 3, n = 1 + rng() % 14;
    long long span = mode == 0 ? 5 : mode == 1 ? 40 : 1000000000;
    long long D = mode == 2 ? (long long)(rng() % 1000000001) : (long long)(rng() % (span / 2 + 1));
    printf("%d %lld\n", n, D);
    for (int i = 0; i < n; ++i) printf(i ? " %lld" : "%lld", (long long)(rng() % (span + 1)));
    printf("\n");
}
