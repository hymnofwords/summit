#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000047 + 106);
    int n = 1 + rng() % 12, mode = rng() % 3;
    for (int i = 0; i < n; ++i) putchar(mode == 0 ? "ab"[rng() % 2] : mode == 1 ? "aaab"[rng() % 4] : "abbb"[rng() % 4]);
    putchar('\n');
}
