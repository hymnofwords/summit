#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 81);
    int n = 1 + rng() % 4;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", 1 + (int)(rng() % 5), i + 1 < n ? ' ' : '\n');
}
