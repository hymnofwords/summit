#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 30;
    printf("%d\n", n);
    for (int i = 1; i <= n; ++i) printf("%d ", 1 + (int)(rng() % n));
    printf("\n10\n");
    for (int i = 0; i < 10; ++i) printf("%d %llu\n", 1 + (int)(rng() % n), (unsigned long long)(rng() % 2 ? rng() % 80 : rng() % 1000000000000000000ULL));
}
