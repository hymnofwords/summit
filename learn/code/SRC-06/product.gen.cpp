#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5051 + 3);
    int mode = rng() % 3, n = 1 + rng() % 10;
    long long maxv = mode == 0 ? 3 : mode == 1 ? 9 : 1000000000;
    long long K = mode == 2 ? 1 + rng() % 1000000000 : 1 + rng() % 40;
    printf("%d %lld\n", n, K);
    for (int i = 0; i < n; ++i) printf(i ? " %lld" : "%lld", 1 + (long long)(rng() % maxv));
    printf("\n");
}
