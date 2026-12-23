#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9473 + 101);
    int n = 1 + rng() % 12, q = 1 + rng() % 8, mode = rng() % 3;
    vector<int> a(n);
    set<int> used;
    for (int& x : a) {
        do x = mode == 0 ? (int)(rng() % 30) : mode == 1 ? (int)(rng() % 2000000001) - 1000000000 : (int)(rng() % 5) * 250000000 - 500000000 + (int)(rng() % 3);
        while (!used.insert(x).second);
    }
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; ++i) printf("%d%c", a[i], i + 1 == n ? '\n' : ' ');
    for (int i = 0; i < q; ++i) {
        if (rng() % 2) printf("K %d\n", 1 + (int)(rng() % n));
        else printf("R %d\n", mode == 1 ? (int)(rng() % 2000000001) - 1000000000 : (int)(rng() % 34) - 2);
    }
}
