#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 122949823 + 8);
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) {
        int mode = rng() % 3;
        long long k = mode == 0 ? 1 + rng() % 4 : mode == 1 ? 1 + rng() % 30 : 1 + rng() % 1000000000;
        long long n = mode == 0 ? 1 + rng() % 7 : 1 + rng() % 600;
        printf("%lld %lld\n", k, n);
    }
}
