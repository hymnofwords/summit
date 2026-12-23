#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 104729 + 3);
    int n = 1 + rng() % 14, k = 1 + rng() % 5, t = rng() % 6;
    printf("%d %d %d\n", n, k, t);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(rng() % 10), i + 1 < n ? ' ' : '\n');
}
