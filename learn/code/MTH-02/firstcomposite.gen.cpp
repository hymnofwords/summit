#include <bits/stdc++.h>
using namespace std;

int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 5);
    int style = rng() % 4;
    long long a = rng() % 4, b = rng() % 6, c = rng() % 50 + (rng() % 3 == 0 ? 0 : 1);
    if (style == 1) { a = 1; b = 1; c = 41; }                   // Euler's polynomial
    if (style == 2) { a = rng() % 3; b = rng() % 3; c = 2 + rng() % 3 * 3; }
    long long limit = rng() % 60;
    printf("%lld %lld %lld %lld\n", a, b, c, limit);
}
