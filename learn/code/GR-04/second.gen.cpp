#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 309);
    int n = 1 + rng() % 6, m = n == 1 ? rng() % 3 : rng() % 11, maxw = rng() % 2 ? 3 : 6;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % maxw));
}
