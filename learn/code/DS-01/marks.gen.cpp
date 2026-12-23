#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 3);
    int n = 1 + rng() % 12;
    long long hi = rng() % 4 == 0 ? 1000000 : 1 + rng() % 7;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld%c", (long long)(rng() % (hi + 1)), i + 1 < n ? ' ' : '\n');
}
