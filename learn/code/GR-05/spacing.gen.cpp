#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 1717);
    int n = 1 + rng() % 7, extra = rng() % 5, hi = 1 + rng() % 9, k = 1 + rng() % n;
    vector<array<int, 3>> e;
    for (int v = 2; v <= n; ++v) e.push_back({v, 1 + (int)(rng() % (v - 1)), 1 + (int)(rng() % hi)});
    for (int i = 0; i < extra; ++i) e.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n), 1 + (int)(rng() % hi)});
    shuffle(e.begin(), e.end(), rng);
    printf("%d %d %d\n", n, (int)e.size(), k);
    for (auto& x : e) printf("%d %d %d\n", x[0], x[1], x[2]);
}
