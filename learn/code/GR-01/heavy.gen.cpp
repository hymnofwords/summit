#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3000017 + 4);
    int n = 2 + rng() % 7, m = rng() % 13;
    int hi = rng() % 3 == 0 ? 3 : rng() % 2 ? 20 : 1000000000;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int u = 1 + rng() % n, v = 1 + rng() % (n - 1);
        if (v >= u) ++v;
        printf("%d %d %d\n", u, v, 1 + (int)(rng() % hi));
    }
}
