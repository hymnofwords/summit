#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2689 + 19);
    int mode = rng() % 3, n = 1 + rng() % 12, q = rng() % (mode == 0 ? 3 : 10);
    printf("%d %d\n", n, q);
    for (int i = 0; i < q; ++i) {
        int l = 1 + rng() % n, r = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (mode == 2 && rng() % 2) r = n;                        // many operations end at the last lamp
        printf("%d %d\n", l, r);
    }
}
