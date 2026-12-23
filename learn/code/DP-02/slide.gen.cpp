#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 40);
    int n = 1 + rng() % 12, k = 1 + rng() % 4, pits = rng() % 4;
    printf("%d %d\n", n, k);
    for (int i = 0; i < n; ++i) putchar(rng() % 4 < (unsigned)pits ? '#' : '.');
    putchar('\n');
}
