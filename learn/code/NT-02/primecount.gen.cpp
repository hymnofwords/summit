#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7121 + 3);
    int mode = rng() % 3, q = 1 + rng() % 6;
    int top = mode == 0 ? 30 : mode == 1 ? 200 : 3000;
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) {
        int l = 1 + rng() % top, r = 1 + rng() % top;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
}
