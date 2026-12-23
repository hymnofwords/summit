#include <bits/stdc++.h>
using namespace std;
// Random tree generator: three shapes (uniform, path-like, star-like), random labels, random edge directions.
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 20);
    int n = 1 + (int)(rng() % (10 - 1 + 1));
    int mode = rng() % 3;
    vector<int> label(n);
    iota(label.begin(), label.end(), 1);
    shuffle(label.begin(), label.end(), rng);
    vector<pair<int, int>> edges;
    for (int i = 1; i < n; ++i) {
        int p;
        if (mode == 0) p = rng() % i;
        else if (mode == 1) p = max(0, i - 1 - (int)(rng() % 2));
        else p = (rng() % 2) ? 0 : (int)(rng() % i);
        int a = label[i], b = label[p];
        if (rng() % 2) swap(a, b);
        edges.push_back({a, b});
    }
    shuffle(edges.begin(), edges.end(), rng);
    int k = 1 + (int)(rng() % n);
    printf("%d %d\n", n, k);
    for (int i = 1; i <= n; ++i) printf("%lld%c", (long long)(-9 + (long long)(rng() % (19ULL))), i == n ? '\n' : ' ');
    for (auto [a, b] : edges) printf("%d %d\n", a, b);
}
