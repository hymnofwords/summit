#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4099 + 11);
    int n = 1 + rng() % 14, k = 1 + rng() % n;
    int mode = rng() % 3;
    printf("%d %d\n", n, k);
    for (int i = 0; i < n; ++i) {
        long long v;
        if (mode == 0) v = (long long)(rng() % 5) - 2;                       // many duplicates
        else if (mode == 1) v = (long long)(rng() % 21) - 10;
        else v = (rng() % 2 ? 1 : -1) * (long long)(900000000 + rng() % 100000001);   // large values
        printf("%lld%c", v, i + 1 == n ? '\n' : ' ');
    }
}
