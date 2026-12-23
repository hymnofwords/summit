#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000067 + 75);
    int n = 1 + rng() % 12, mode = rng() % 3;
    printf("%d\n", n);
    long long cur = 5;
    for (int i = 0; i < n; ++i) {
        if (mode == 0) cur = 1 + (int)(rng() % 9);
        else if (mode == 1) cur = max(1LL, cur + (long long)(rng() % 5) - 2);
        else cur = cur + 1 + (int)(rng() % 2);
        printf("%lld%c", cur, i + 1 < n ? ' ' : '\n');
    }
}
