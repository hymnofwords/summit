#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 307);
    int n = 1 + rng() % 6, m = rng() % 13;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) p[i] = (int)(rng() % 19) - 9;     // potentials: cost = w + p[a] - p[b] with w >= 0 has no negative cycle
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int a = 1 + rng() % n, b = 1 + rng() % n;
        printf("%d %d %d\n", a, b, (int)(rng() % 8) + p[a] - p[b]);
    }
}
