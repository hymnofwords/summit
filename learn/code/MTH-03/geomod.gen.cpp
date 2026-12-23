#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 13);
    long long r = 1 + rng() % 12, n = 1 + rng() % 40, m = 2 + rng() % 60;
    if (rng() % 3 == 0) { r = 1 + rng() % 1000000000LL; n = 1 + rng() % 1000000000000000000LL; m = 2 + rng() % 999999999LL; }
    printf("%lld %lld %lld\n", r, n, m);
}
