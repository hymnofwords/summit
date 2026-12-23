#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8191 + 3);
    int n = 1 + rng() % 9, top = 1 + rng() % 25;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d%c", (int)(1 + rng() % top), i + 1 < n ? ' ' : '\n');
}
