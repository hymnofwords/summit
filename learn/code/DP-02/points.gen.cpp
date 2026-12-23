#include <bits/stdc++.h>
using namespace std;
// Random small instances; half of them use costs near 10^9 so that the cost cannot be a table index.
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 32);
    int n = 1 + rng() % 10, P = 1 + rng() % 20;
    bool big = rng() % 2;
    printf("%d %d\n", n, P);
    for (int i = 0; i < n; ++i) printf("%lld %d\n", big ? 900000000LL + (long long)(rng() % 100000000) : 1 + (long long)(rng() % 30), 1 + (int)(rng() % 9));
}
