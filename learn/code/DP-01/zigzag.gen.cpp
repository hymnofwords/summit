#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000069 + 76);
    int n = 1 + rng() % 13, range = 2 + rng() % 9;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(rng() % range), i + 1 < n ? ' ' : '\n');
}
