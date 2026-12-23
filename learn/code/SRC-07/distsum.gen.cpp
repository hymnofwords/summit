#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 15485863 + 3);
    int M = 1 + rng() % 16, k = 1 + rng() % M;
    int lo = k * (k + 1) / 2, hi = k * M - k * (k - 1) / 2;
    int S = (rng() % 5 == 0) ? 1 + rng() % 200 : lo + (hi >= lo ? rng() % (hi - lo + 1) : 0);
    printf("%d %d %d\n", M, k, S);
}
