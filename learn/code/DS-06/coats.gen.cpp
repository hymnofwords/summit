#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 12);
    int n = 1 + rng() % 9, q = rng() % 8;
    printf("%d %d\n", n, q);
    for (int i = 0; i < q; ++i) {
        int l = 1 + rng() % n, r = 1 + rng() % n;
        if (l > r) swap(l, r);
        printf("%d %d %d\n", l, r, 1 + (int)(rng() % 5));
    }
}
