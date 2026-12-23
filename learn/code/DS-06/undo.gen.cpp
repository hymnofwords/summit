#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 24);
    int n = 1 + rng() % 6, q = 1 + rng() % 14;
    printf("%d %d\n", n, q);
    for (int i = 0; i < q; ++i) {
        int t = rng() % 4;
        if (t <= 1) printf("U %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
        else if (t == 2) printf("Z\n");
        else printf("S %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
    }
}
