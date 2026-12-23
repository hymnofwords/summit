#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 505);
    int n = 1 + rng() % 8, m = rng() % 14, hi = 1 + rng() % 5;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % hi));
}
