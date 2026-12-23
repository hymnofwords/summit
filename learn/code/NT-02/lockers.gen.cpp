#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2311 + 43);
    int mode = rng() % 3, q = 1 + rng() % 6;
    int top = mode == 0 ? 20 : mode == 1 ? 120 : 3000;
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) printf("%d\n", 1 + (int)(rng() % top));
}
