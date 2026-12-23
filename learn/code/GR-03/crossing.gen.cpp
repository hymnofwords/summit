#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000089 + 211);
    int n = 1 + rng() % 6, p = n < 2 ? 0 : rng() % 5;
    printf("%d %d\n", n, p);
    for (int i = 0; i < p; ++i) {
        int a = 1 + rng() % n, b = 1 + rng() % n;
        if (a == b) b = a % n + 1;
        printf("%d %d\n", a, b);
    }
}
