#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 41);
    int n = 1 + rng() % 7;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", 1 + (int)(rng() % 30), i + 1 < n ? ' ' : '\n');
}
