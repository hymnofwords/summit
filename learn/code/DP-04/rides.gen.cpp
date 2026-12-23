#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 7;
    long long x = 1 + rng() % 30;
    printf("%d %lld\n", n, x);
    for (int i = 0; i < n; ++i) printf("%lld ", 1 + (long long)(rng() % x));
    printf("\n");
}
