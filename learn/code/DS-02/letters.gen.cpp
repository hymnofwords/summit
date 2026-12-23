#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7177 + 13);
    int n = 1 + rng() % 15, q = 1 + rng() % 10, k = 1 + rng() % 4;
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; ++i) putchar('a' + rng() % k);
    putchar('\n');
    while (q--) {
        int l = 1 + rng() % n, r = l + rng() % (n - l + 1);
        printf("%d %d %c\n", l, r, (char)('a' + rng() % (k + 1)));
    }
}
