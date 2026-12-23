#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 15);
    int n = 1 + rng() % 7, m = rng() % 9;
    bool big = rng() % 4 == 0;
    long long B = big ? 1000000000LL : 3 + (long long)(rng() % 9);
    printf("%d %d %lld\n", n, m, B);
    for (int i = 1; i <= n; ++i) printf("%lld%c", big ? B - (long long)(rng() % 2) : 1 + (long long)(rng() % B), i < n ? ' ' : '\n');
    for (int i = 0; i < m; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
}
