#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3571 + 17);
    int mode = rng() % 3, n = 1 + rng() % (mode == 0 ? 2 : 6);
    int M = 1 + rng() % (mode == 2 ? 40 : 12);
    long long maxHundredths = mode == 0 ? 500 : mode == 1 ? 3000 : 100000000;   // up to 1,000,000.00
    printf("%d %d\n", n, M);
    for (int i = 0; i < n; ++i) {
        long long v = 1 + rng() % maxHundredths;
        printf(i ? " %lld.%02lld" : "%lld.%02lld", v / 100, v % 100);
    }
    printf("\n");
}
