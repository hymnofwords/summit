#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 306);
    int n = 1 + rng() % 5, m = rng() % 9;
    int lo = rng() % 3 == 0 ? -6 : -2;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), lo + (int)(rng() % 10));
}
