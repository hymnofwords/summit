#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6311 + 71);
    int n = 1 + rng() % 8, k = 1 + rng() % 6;
    printf("%d %d\n", n, k);
    for (int i = 0; i < n; ++i) printf("%llu%c", rng() % (1ULL << k), i + 1 < n ? ' ' : '\n');
}
