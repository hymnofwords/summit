#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 49979687 + 21);
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) {
        int mode = rng() % 4;
        ull lim = 1000000000000000000ULL;
        ull m = mode == 0 ? 1 + rng() % 20 : mode == 1 ? 1000000007 : mode == 2 ? lim - rng() % 3 : 1 + rng() % lim;
        ull a = mode == 0 ? rng() % 50 : rng() % (lim + 1), b = mode == 0 ? rng() % 50 : rng() % (lim + 1);
        if (rng() % 6 == 0) a = m - 1;
        if (rng() % 6 == 0) b = m - 1;
        printf("%llu %llu %llu\n", a, b, m);
    }
}
