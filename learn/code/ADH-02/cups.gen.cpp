#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 15485863 + 7);
    int n = 1 + rng() % 8, q = 1 + rng() % 10;
    printf("%d %d\n", n, q);
    for (int i = 0; i < q; ++i) {
        if (rng() % 2) printf("S %d %d\n", (int)(1 + rng() % n), (int)(1 + rng() % n));
        else printf("R %d\n", (int)(rng() % (rng() % 3 == 0 ? 1000000000 : 25)));
    }
}
