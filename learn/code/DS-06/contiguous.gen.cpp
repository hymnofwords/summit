#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 16);
    int n = 1 + rng() % 8, m = rng() % 7, q = 1 + rng() % 5;
    printf("%d %d %d\n", n, m, q);
    for (int i = 0; i < m; ++i) {
        int a = 1 + rng() % n;
        int b = rng() % 2 ? min(n, a + 1) : 1 + (int)(rng() % n);
        printf("%d %d\n", a, b);
    }
    for (int i = 0; i < q; ++i) printf("%d\n", 1 + (int)(rng() % n));
}
