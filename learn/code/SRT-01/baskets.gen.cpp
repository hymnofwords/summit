#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3331 + 19);
    int n = 1 + rng() % 12;
    int low = rng() % 8, high = low + rng() % 6;
    printf("%d %d %d\n", n, low, high);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(rng() % 16) - 2, i + 1 < n ? ' ' : '\n');
}
