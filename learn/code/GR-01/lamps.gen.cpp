#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 11000027 + 10);
    int n = 1 + rng() % 8, k = 1 + rng() % 9, density = 10 + rng() % 80;
    printf("%d %d\n", n, k);
    for (int i = 0; i < k; ++i) { for (int j = 0; j < n; ++j) putchar((int)(rng() % 100) < density ? '1' : '0'); putchar('\n'); }
}
