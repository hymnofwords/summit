#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 5);
    int q = 1 + rng() % 8;
    printf("%d\n", q);
    while (q--) {
        bool big = rng() % 3 == 0;
        long long ar = big ? 1000000000000000000LL : 30, br = big ? 1000000000000000000LL : 9;
        long long a = (long long)(rng() % (2 * ar + 1)) - ar, b = 1 + rng() % br;
        printf("%lld %lld\n", a, b);
    }
}
