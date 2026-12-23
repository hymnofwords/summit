#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000039 + 84);
    int n = 1 + rng() % 6;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    printf("%d %d\n", n, (int)(rng() % 14));
    for (int i = 0; i < n; ++i) printf("%d%c", p[i], i + 1 < n ? ' ' : '\n');
}
