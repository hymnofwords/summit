#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4001 + 29);
    int n = 1 + rng() % 12;
    int mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        long long p, q;
        if (mode == 0) { p = (long long)(rng() % 9) - 4; q = (long long)(rng() % 8) + 1; }
        else if (mode == 1) { long long k = (long long)(rng() % 1000000) + 1; p = ((long long)(rng() % 5) - 2) * k; q = ((long long)(rng() % 3) + 1) * k; }
        else { p = (long long)(rng() % 2000000001ULL) - 1000000000LL; q = (long long)(rng() % 1000000000ULL) + 1; }
        if (rng() % 2) { p = -p; q = -q; }
        printf("%lld %lld\n", p, q);
    }
}
