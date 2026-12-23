#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5851 + 29);
    int mode = rng() % 3, q = 1 + rng() % 6;
    int top = mode == 0 ? 40 : mode == 1 ? 1000 : 100000;
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) printf("%d\n", 2 + (int)(rng() % (top - 1)));
}
