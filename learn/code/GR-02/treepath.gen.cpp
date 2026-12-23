#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000121 + 30);
    int n = 1 + rng() % 9, q = 1 + rng() % 6, mode = rng() % 3;
    vector<int> perm(n); iota(perm.begin(), perm.end(), 1); shuffle(perm.begin(), perm.end(), rng);
    printf("%d %d\n", n, q);
    for (int i = 2; i <= n; ++i) {
        int p = mode == 0 ? i - 1 : mode == 1 ? 1 : 1 + (int)(rng() % (i - 1));
        int x = perm[i - 1], y = perm[p - 1];
        if (rng() % 2) swap(x, y);
        printf("%d %d\n", x, y);
    }
    for (int i = 0; i < q; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
}
