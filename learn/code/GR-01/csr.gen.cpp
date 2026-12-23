#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6000011 + 7);
    int n = 1 + rng() % 8, m = rng() % 15;
    int loopPct = rng() % 4 == 0 ? 0 : 15;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int u = 1 + rng() % n, v = 1 + rng() % n;
        if (n > 1 && u == v && (int)(rng() % 100) >= loopPct) v = u % n + 1;
        printf("%d %d\n", u, v);
    }
}
