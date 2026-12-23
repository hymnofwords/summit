#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 51);
    int n = 1 + rng() % 7, m = n >= 2 ? rng() % 11 : 0;
    int cap = rng() % 2 ? 4 : 12;
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 1);
    shuffle(perm.begin(), perm.end(), rng);
    printf("%d %d\n", n, m);
    for (int v = 1; v <= n; ++v) printf("%d%c", 1 + (int)(rng() % cap), v < n ? ' ' : '\n');
    for (int i = 0; i < m; ++i) {
        int x = rng() % n, y = rng() % n;
        while (x == y) y = rng() % n;
        if (x > y) swap(x, y);
        printf("%d %d\n", perm[x], perm[y]);
    }
}
