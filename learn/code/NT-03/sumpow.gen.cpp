#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 373587883 + 3);
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) {
        int mode = rng() % 4;
        long long n = mode == 0 ? 1 + rng() % 30 : mode == 1 ? 1000000007 + (long long)(rng() % 9) - 4 : mode == 2 ? 1 + rng() % 3000000000LL : 500000003 + (long long)(rng() % 5);
        if (n < 1) n = 1;
        printf("%d %lld\n", 1 + (int)(rng() % 3), n);
    }
}
