#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 703710677 + 12);
    int n = 1 + rng() % 8, m = rng() % (n * (n - 1) / 2 + 1);
    set<pair<int, int>> e;
    for (int i = 0; i < m && n > 1; ++i) {
        int u = 1 + rng() % n, v = 1 + rng() % n;
        if (u == v) continue;
        if (u > v) swap(u, v);
        e.insert({u, v});
    }
    printf("%d %d\n", n, (int)e.size());
    for (auto [u, v] : e) printf("%d %d\n", u, v);
}
