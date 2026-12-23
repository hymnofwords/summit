#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 899809363 + 15);
    int q = 1 + rng() % 5;
    printf("%d\n", q);
    while (q--) {
        int mode = rng() % 3, hi = mode == 0 ? 6 : mode == 1 ? 20 : 100;
        int b1 = 1 + rng() % hi, a1 = 1 + rng() % b1, b2 = 1 + rng() % hi, a2 = 1 + rng() % b2;
        printf("%d %d %d %d\n", a1, b1, a2, b2);
    }
}
