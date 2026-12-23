#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7937 + 43);
    int n = 1 + rng() % 8, mode = rng() % 3;
    int top = mode == 0 ? 10 : mode == 1 ? 1000000000 : 40;
    int scale = mode == 2 ? 25000000 : 1;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        int a = (int)(rng() % (top + 1)), b = (int)(rng() % (top + 1));
        while (a == b) b = (int)(rng() % (top + 1));
        if (a > b) swap(a, b);
        if (scale > 1) { a = a * scale; b = b * scale; }
        printf("%d %d\n", a, b);
    }
}
