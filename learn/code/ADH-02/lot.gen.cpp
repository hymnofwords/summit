#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 32749 + 5);
    int c = 1 + rng() % 4, m = 1 + rng() % 14, ids = 1 + rng() % 5;
    printf("%d %d\n", c, m);
    for (int i = 0; i < m; ++i) printf("%c %d\n", rng() % 5 < 3 ? 'A' : 'L', (int)(1 + rng() % ids));
}
