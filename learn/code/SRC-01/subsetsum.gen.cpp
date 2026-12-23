#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7727 + 29);
    int n = 1 + rng() % 12;
    printf("%d %d\n", n, (int)(1 + rng() % 20));
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(1 + rng() % 8), i + 1 < n ? ' ' : '\n');
}
