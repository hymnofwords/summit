#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7907 + 23);
    int mode = rng() % 3, n = 1 + rng() % 10;
    int top = mode == 0 ? 12 : mode == 1 ? 60 : 1000000;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf(i ? " %d" : "%d", 1 + (int)(rng() % top));
    printf("\n");
}
