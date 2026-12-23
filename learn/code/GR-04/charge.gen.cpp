#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 303);
    int n = 1 + rng() % 5, m = n == 1 ? 0 : rng() % 8, C = 1 + rng() % 6;
    printf("%d %d %d\n", n, m, C);
    for (int i = 1; i <= n; ++i) printf("%d%c", 1 + (int)(rng() % 5), i == n ? '\n' : ' ');
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % 5));
}
