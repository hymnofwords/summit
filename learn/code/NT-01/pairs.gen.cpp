#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 3);
    int n = 1 + rng() % 12;
    long long range = rng() % 3 == 0 ? 1000000000000000000LL : 20;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%lld%c", (long long)(rng() % (2 * range + 1)) - range, i + 1 < n ? ' ' : '\n');
}
