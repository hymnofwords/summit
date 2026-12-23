#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6571 + 41);
    int n = 2 + rng() % 5;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) printf("%d%c", i == j ? 0 : (int)(1 + rng() % 20), j + 1 < n ? ' ' : '\n');
    }
    int m = rng() % 4;
    printf("%d\n", m);
    for (int i = 0; i < m; ++i) {
        int a = 1 + rng() % n, b = 1 + rng() % n;
        if (a == b) b = a % n + 1;
        printf("%d %d\n", a, b);
    }
}
