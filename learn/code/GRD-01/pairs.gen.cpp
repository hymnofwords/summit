#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 15485863 + 7);
    int n = 2 * (1 + rng() % 4), top = 1 + rng() % 12;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(1 + rng() % top), i + 1 < n ? ' ' : '\n');
}
