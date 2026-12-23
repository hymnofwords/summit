#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 71);
    int n = 1 + rng() % 6, m = rng() % 10;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
}
