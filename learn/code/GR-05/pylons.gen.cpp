#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 303);
    int n = 1 + rng() % 8, hi = 1 + rng() % 12;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d %d\n", (int)(rng() % (hi + 1)), (int)(rng() % (hi + 1)));
}
