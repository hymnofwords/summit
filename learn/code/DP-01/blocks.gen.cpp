#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000071 + 77);
    int n = 1 + rng() % 11, k = 1 + rng() % n, top = 1 + rng() % 12;
    printf("%d %d\n", n, k);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(rng() % (top + 1)), i + 1 < n ? ' ' : '\n');
}
