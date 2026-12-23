#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 101);
    int n = 1 + rng() % 8, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long v = mode == 0 ? (long long)(rng() % 20) - 10 : mode == 1 ? (long long)(rng() % 1000000000) : -(long long)(rng() % 1000000000);
        printf("%lld%c", v, i + 1 < n ? ' ' : '\n');
    }
}
