#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 275604541 + 2);
    long long ps[] = {23, 29, 31, 101, 998244353, 1000000007};
    long long p = ps[rng() % 6];
    int r = rng() % 12, b = rng() % 12;
    if (r + b == 0) b = 1;
    int k = rng() % (r + b + 1);
    if (k > 10) k = 10;
    printf("%lld\n%d %d %d\n", p, r, b, k);
}
