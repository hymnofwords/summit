#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4799 + 23);
    int n = 1 + rng() % 12, top = 1 + rng() % 8;
    printf("%d %d\n", n, (int)(1 + rng() % n));
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(rng() % top) - 3, i + 1 < n ? ' ' : '\n');
}
