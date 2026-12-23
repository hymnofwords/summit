#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 33);
    int n = 1 + rng() % 12, m = 1 + rng() % 7;
    printf("%d %d\n", n, m);
    for (int i = 0; i < n; ++i) printf("%lld%c", 1 + (long long)(rng() % 1000000000), i + 1 < n ? ' ' : '\n');
}
