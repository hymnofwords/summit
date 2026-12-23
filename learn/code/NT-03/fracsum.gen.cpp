#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 573259391 + 12);
    long long ps[] = {31, 37, 101, 998244353, 1000000007};
    long long p = ps[rng() % 5];
    int n = 1 + rng() % 7, mode = rng() % 3;
    printf("%lld %d\n", p, n);
    for (int i = 0; i < n; ++i) {
        long long a = mode == 0 ? rng() % 30 : mode == 1 ? 1000000000 + (long long)(rng() % 9) - 4 : (long long)(rng() % 1000000000000000001ULL);
        printf("%lld %d\n", a, 1 + (int)(rng() % 29));
    }
}
