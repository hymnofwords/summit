#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5381 + 17);
    int mode = rng() % 3, q = 1 + rng() % 6;
    int n = mode == 0 ? 12 : mode == 1 ? 60 : 500;
    printf("%d %d\n", n, q);
    for (int i = 0; i < q; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % 9));
}
