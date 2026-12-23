#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 202);
    int n = 1 + rng() % 7, m = rng() % 9, k = rng() % 4, hi = 2 + rng() % 8;
    printf("%d %d %d\n", n, m, k);
    for (int i = 0; i < k; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % hi));
}
