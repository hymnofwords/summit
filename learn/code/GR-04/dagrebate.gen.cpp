#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 310);
    int n = 1 + rng() % 7, m = n == 1 ? 0 : rng() % 13;
    bool big = rng() % 4 == 0;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int a = 1 + rng() % (n - 1), b = a + 1 + rng() % (n - a);
        long long c = big ? (rng() % 2 ? 1 : -1) * 1000000000LL + (long long)(rng() % 3) : (long long)(rng() % 15) - 7;
        printf("%d %d %lld\n", a, b, c);
    }
}
