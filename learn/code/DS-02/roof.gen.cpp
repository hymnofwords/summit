#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5113 + 19);
    int n = 1 + rng() % 12, m = rng() % 10;
    printf("%d %d\n", n, m);
    while (m--) {
        int l = 1 + rng() % n, r = l + rng() % (n - l + 1);
        long long x = rng() % 4 == 0 ? (long long)(rng() % 2000001) - 1000000 : (long long)(rng() % 9) - 4;
        printf("%d %d %lld\n", l, r, x);
    }
}
