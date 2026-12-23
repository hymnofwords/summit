#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 11);
    long long a = 1 + rng() % 20, d = rng() % 15, S = 1 + rng() % 3000;
    if (rng() % 4 == 0) { a = 1 + rng() % 1000000000LL; d = rng() % 1000000000LL; S = 1 + rng() % 1000000000000000000LL; if (d == 0) d = 1; if (a < 1000000 && d < 1000000) d = 1000000; }
    printf("%lld %lld %lld\n", a, d, S);
}
