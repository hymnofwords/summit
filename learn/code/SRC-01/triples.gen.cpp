#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9973 + 17);
    int n = rng() % 10;
    long long t = (long long)(rng() % 15) - 3;
    printf("%d %lld\n", n, t);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(rng() % 9) - 2, i + 1 < n ? ' ' : '\n');
    if (n == 0) printf("\n");
}
