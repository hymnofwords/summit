#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000037 + 83);
    int n = 1 + rng() % 10, lit = (int)(rng() % 3);
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) putchar('0' + (int)(rng() % (lit == 0 ? 2 : lit == 1 ? 4 : 8) == 0));
    putchar('\n');
}
