#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 1818);
    int n = 1 + rng() % 8, m = rng() % 11, q = rng() % 6;
    printf("%d %d %d\n", n, m, q);
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % 9));
    for (int i = 0; i < q; ++i) printf("%d ", (int)(rng() % 11));
    printf("\n");
}
