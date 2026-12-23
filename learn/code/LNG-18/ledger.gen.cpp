#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2713 + 5);
    int n = 1 + rng() % 12, m = 1 + rng() % 10, lab = 1 + rng() % 6;
    printf("%d %d\n", n, m);
    for (int i = 0; i < n; ++i) printf("%d %d %d\n", (int)(rng() % lab), (int)(rng() % lab), (int)(rng() % 15) - 5);
    for (int i = 0; i < m; ++i) printf("%d %d\n", (int)(rng() % (lab + 1)), (int)(rng() % (lab + 1)));
}
