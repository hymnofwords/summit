#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 312);
    int n = 1 + rng() % 6, m = rng() % 11;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int s = rng() % 12, e = s + rng() % 6;
        printf("%d %d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), s, e);
    }
}
