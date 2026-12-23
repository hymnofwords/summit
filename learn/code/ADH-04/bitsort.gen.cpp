#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000033 + 82);
    int n = 1 + rng() % 10, mode = rng() % 3;
    for (int i = 0; i < n; ++i) putchar(mode == 0 ? '0' + (int)(rng() % 2) : mode == 1 ? ('0' + (int)(rng() % 4 == 0)) : ('0' + (int)(rng() % 4 != 0)));
    putchar('\n');
}
