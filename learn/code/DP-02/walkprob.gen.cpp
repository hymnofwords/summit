#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 39);
    int L = 2 + rng() % 6, T = rng() % 14, b = 1 + rng() % 9, a = rng() % (b + 1), s = 1 + rng() % (L - 1);
    printf("%d %d %d %d %d\n", L, T, a, b, s);
}
