#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7951 + 53);
    int n = 1 + rng() % 8, mode = rng() % 3;
    long long hi = mode == 0 ? 6 : mode == 1 ? 12 : 1000000000;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long a = (long long)(rng() % (hi + 1)), b = (long long)(rng() % (hi + 1));
        if (a > b) swap(a, b);
        printf("%lld %lld\n", a, b);
    }
}
