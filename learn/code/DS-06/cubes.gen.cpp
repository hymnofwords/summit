#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 22);
    int n = 1 + rng() % 7, q = 1 + rng() % 12;
    printf("%d %d\n", n, q);
    for (int i = 0; i < q; ++i) {
        if (rng() % 2) printf("M %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
        else printf("C %d\n", 1 + (int)(rng() % n));
    }
}
