#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 101);
    int n = 1 + rng() % 7, m = rng() % 11, hi = 2 + rng() % 8;
    printf("%d %d\n", n, m);
    for (int v = 0; v < n; ++v) printf("%d ", 1 + (int)(rng() % (hi + 3)));
    printf("\n");
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % hi));
}
