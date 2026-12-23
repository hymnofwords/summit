#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int k = 1 + rng() % 4;
    printf("%d %d\n", k, 1 + (int)(rng() % 300));
    for (int i = 0; i < k; ++i) printf("%d%c", 1 + (int)(rng() % (k == 4 ? 2 : 7)), i + 1 < k ? ' ' : '\n');
}
