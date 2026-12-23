#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 17000023 + 12);
    int n = 1 + rng() % 10, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 2; i <= n; ++i) printf("%d%c", mode == 0 ? i - 1 : mode == 1 ? 1 : 1 + (int)(rng() % (i - 1)), i < n ? ' ' : '\n');
    if (n == 1) printf("\n");
}
