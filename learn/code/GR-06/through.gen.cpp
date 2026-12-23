#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 61);
    int n = 1 + rng() % 7, m = n >= 2 ? rng() % 12 : 0;
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 1);
    shuffle(perm.begin(), perm.end(), rng);
    printf("%d %d %d\n", n, m, 1 + (int)(rng() % n));
    for (int i = 0; i < m; ++i) {
        int x = rng() % n, y = rng() % n;
        while (x == y) y = rng() % n;
        if (x > y) swap(x, y);
        printf("%d %d\n", perm[x], perm[y]);
    }
}
