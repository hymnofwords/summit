#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5003 + 41);
    int n = 1 + rng() % 11, mode = rng() % 3, k = 1 + rng() % 3;
    int pages = mode == 0 ? 3 : mode == 1 ? 5 : 1000000000;
    printf("%d %d\n", k, n);
    vector<int> pool;
    for (int i = 0; i < 6; ++i) pool.push_back(1 + (int)(rng() % pages));
    for (int i = 0; i < n; ++i) printf("%d%c", mode == 2 ? pool[rng() % 6] : 1 + (int)(rng() % pages), i + 1 < n ? ' ' : '\n');
}
