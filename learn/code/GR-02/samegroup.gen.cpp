#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000039 + 24);
    int n = 1 + rng() % 10, m = rng() % 10, q = 1 + rng() % 8;
    printf("%d %d %d\n", n, m, q);
    for (int i = 0; i < m; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
    for (int i = 0; i < q; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
}
