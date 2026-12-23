#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9001 + 17);
    int n = 1 + rng() % 7, mode = rng() % 3;
    long long hi = mode == 0 ? 2 : mode == 1 ? 12 : 1000000000;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld%c", 1 + (long long)(rng() % hi), i + 1 < n ? ' ' : '\n');
}
