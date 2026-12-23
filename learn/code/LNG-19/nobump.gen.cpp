#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8419 + 53);
    int n = 1 + rng() % 8;
    long long k = 1 + rng() % 30;
    if (rng() % 3 == 0) k = 1000000000000000000LL - (long long)(rng() % 3);
    printf("%d %lld\n", n, k);
}
