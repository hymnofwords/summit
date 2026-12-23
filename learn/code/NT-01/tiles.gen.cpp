#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7717 + 9);
    long long k = 1 + rng() % 60, a = 1 + rng() % 30, b = 1 + rng() % 30;
    if (rng() % 4 == 0) { a = 1 + rng() % 2000; b = 1 + rng() % 2000; k = 1 + rng() % 6; }
    printf("%lld %lld\n", k * a, k * b);
}
