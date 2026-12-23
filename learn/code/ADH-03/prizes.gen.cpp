#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8191 + 5);
    int M = 1 + rng() % 14, k = 1 + rng() % 7;
    int lo = k * (k + 1) / 2, hi = k <= M ? k * M - k * (k - 1) / 2 : lo;
    int S = (rng() % 5 == 0) ? rng() % (hi + 6) : lo + rng() % (hi - lo + 1);
    printf("%d %d %d\n", S, k, M);
}
