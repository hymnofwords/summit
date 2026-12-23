#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 606);
    int n = 1 + rng() % 9, hi = 1 + rng() % 9, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d ", mode == 0 ? 0 : mode == 1 ? (int)(rng() % (hi + 1)) : 1 + (int)(rng() % 1000000000));
    printf("\n");
}
