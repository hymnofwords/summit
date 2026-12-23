#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 305);
    int n = 1 + rng() % 5, m = rng() % 9, k = rng() % 6;
    printf("%d %d %d\n", n, m, k);
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), (int)(rng() % 14) - 4);
}
