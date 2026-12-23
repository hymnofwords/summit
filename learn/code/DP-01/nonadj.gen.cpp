#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 61);
    int n = 1 + rng() % 12, mode = rng() % 3;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        int v = mode == 0 ? (int)(rng() % 10) : mode == 1 ? -(int)(rng() % 10) : (int)(rng() % 19) - 9;
        printf("%d%c", v, i + 1 < n ? ' ' : '\n');
    }
}
