#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 36);
    int n = 1 + rng() % 9, hi = 2 + rng() % 9;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", 1 + (int)(rng() % hi), i + 1 < n ? ' ' : '\n');
}
