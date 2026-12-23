#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7000003 + 8);
    int n = 1 + rng() % 6, m = rng() % 14;
    int hi = rng() % 3 == 0 ? 3 : rng() % 2 ? 20 : 1000000000;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % hi));
}
