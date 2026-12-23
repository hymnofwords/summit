#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 19);
    int n = 2 + rng() % 6, m = rng() % 9;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int a = 1 + rng() % n, b = 1 + rng() % (n - 1);
        if (b >= a) ++b;
        printf("%d %d\n", a, b);
    }
}
