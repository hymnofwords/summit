#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 6, lo = rng() % (6 * n + 3), hi = lo + rng() % 12;
    printf("%d %d %d\n", n, lo, hi);
}
