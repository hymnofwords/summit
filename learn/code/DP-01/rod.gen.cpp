#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000047 + 67);
    int n = 1 + rng() % 11, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 1; i <= n; ++i) {
        int v = mode == 0 ? 1 + (int)(rng() % 20) : mode == 1 ? 2 * i + (int)(rng() % 3) - 1 : (int)(rng() % 5 == 0 ? 30 : 1 + rng() % 8);
        printf("%d%c", v, i < n ? ' ' : '\n');
    }
}
