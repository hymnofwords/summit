#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 104729 + 5);
    int n = rng() % 9;
    long long D = 2 + rng() % 40, R = 1 + rng() % 14;
    printf("%d %lld %lld\n", n, R, D);
    for (int i = 0; i < n; ++i) printf("%lld%c", 1 + (long long)(rng() % (D - 1)), i + 1 < n ? ' ' : '\n');
    if (n == 0) printf("\n");
}
