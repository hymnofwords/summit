#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 311);
    int n = 1 + rng() % 7, m = n == 1 ? rng() % 3 : rng() % 13;
    bool big = rng() % 4 == 0;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) printf("%d %d %lld\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), big ? 1000000000LL - (long long)(rng() % 3) : 1 + (long long)(rng() % 9));
}
