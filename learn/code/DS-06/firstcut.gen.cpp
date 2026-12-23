#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 17);
    int n = 2 + rng() % 6, m = rng() % 10;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
    vector<int> p(m);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    for (int i = 0; i < m; ++i) printf("%d%c", p[i], i + 1 < m ? ' ' : '\n');
    if (m == 0) printf("\n");
}
