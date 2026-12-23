#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 81);
    int n = 1 + rng() % 6, m = rng() % 10;
    bool loops = rng() % 4 == 0;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int a = 1 + (int)(rng() % n), b = 1 + (int)(rng() % n);
        if (!loops && a == b && n > 1) b = a % n + 1;
        printf("%d %d\n", a, b);
    }
}
