#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 11);
    int n = 1 + rng() % 8, q = rng() % 14;
    printf("%d %d\n", n, q);
    for (int i = 0; i < q; ++i) printf("%d\n", 1 + (int)(rng() % n));
}
