#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3067 + 7);
    int mode = rng() % 3, n = 1 + rng() % 14;
    int c = 1 + rng() % (mode == 0 ? 2 : mode == 1 ? 4 : 6);
    if (c > n && rng() % 2) c = n;                              // sometimes more flavours than sweets: answer -1
    printf("%d %d\n", n, c);
    for (int i = 0; i < n; ++i) printf(i ? " %d" : "%d", 1 + (int)(rng() % c));
    printf("\n");
}
