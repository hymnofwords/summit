#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 34);
    int n = 1 + rng() % 7, m = 1 + rng() % 5, d = rng() % 4;
    printf("%d %d %d\n", n, m, d);
    for (int i = 0; i < n; ++i) printf("%d%c", rng() % 2 ? 0 : 1 + (int)(rng() % m), i + 1 < n ? ' ' : '\n');
}
