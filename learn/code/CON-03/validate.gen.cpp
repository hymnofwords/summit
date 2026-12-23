#include <bits/stdc++.h>
using namespace std;

int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 32452843 + 7);
    long long nmax = rng() % 5 + 1, vmax = rng() % 9 + 1;
    printf("%lld %lld\n", nmax, vmax);
    int style = rng() % 8;
    if (style == 0) return 0;                                   // an empty test file
    long long n = (long long)(rng() % (nmax + 2));              // 0 .. nmax + 1
    printf("%lld\n", n);
    long long count = n;
    int tweak = rng() % 4;
    if (tweak == 0 && count > 0) --count;                       // one number too few
    if (tweak == 1) count += rng() % 3 + 1;                     // extra numbers
    if (n < 0) count = 0;
    for (long long i = 0; i < count; ++i) {
        long long v = (long long)(rng() % (2 * vmax + 3)) - vmax - 1;     // -vmax-1 .. vmax+1
        printf("%lld%c", v, i + 1 < count ? ' ' : '\n');
    }
    if (count == 0) printf("\n");
}
