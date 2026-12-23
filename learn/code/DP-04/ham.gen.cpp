#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 2 + rng() % 7, m = rng() % 30;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) { int a = 1 + rng() % n, b = 1 + rng() % n; if (a == b) b = a % n + 1; printf("%d %d\n", a, b); }
}
