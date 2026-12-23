#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7001 + 3);
    int q = 1 + rng() % 14, mode = rng() % 3;
    printf("%d\n", q);
    while (q--) {
        int c = 1 + rng() % 5;
        int i = mode == 0 ? rng() % 4 : mode == 1 ? 60 + rng() % 4 : rng() % 64;
        if (c == 5) printf("5\n"); else printf("%d %d\n", c, i);
    }
}
