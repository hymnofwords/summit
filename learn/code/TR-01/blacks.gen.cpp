#include <bits/stdc++.h>
using namespace std;
// random labelled tree on 1..n; with rootOne the shape root is node 1; par[] is the parent array for that root
static vector<pair<int, int>> randomTree(mt19937_64& rng, int n, bool rootOne, vector<int>& par) {
    vector<int> label(n);
    iota(label.begin(), label.end(), 1);
    if (rootOne) shuffle(label.begin() + 1, label.end(), rng); else shuffle(label.begin(), label.end(), rng);
    int mode = rng() % 4;
    vector<pair<int, int>> edges;
    par.assign(n + 1, 0);
    for (int i = 1; i < n; ++i) {
        int p = mode == 0 ? i - 1 : mode == 1 ? 0 : mode == 2 ? (int)(rng() % i) : max(0, i - 1 - (int)(rng() % 3));
        edges.push_back({label[p], label[i]});
        par[label[i]] = label[p];
    }
    for (auto& e : edges) if (rng() % 2) swap(e.first, e.second);
    shuffle(edges.begin(), edges.end(), rng);
    return edges;
}
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000051 + 49);
    int n = 1 + rng() % 9;
    vector<int> par;
    auto edges = randomTree(rng, n, false, par);
    int bias = rng() % 3;
    printf("%d\n", n);
    for (int v = 1; v <= n; ++v) printf("%d%c", bias == 0 ? 1 : bias == 1 ? (int)(rng() % 2) : (int)(rng() % 5 == 0), v < n ? ' ' : '\n');
    for (auto [a, b] : edges) printf("%d %d\n", a, b);
    int q = 1 + rng() % 6;
    printf("%d\n", q);
    while (q--) printf("%d\n", 1 + (int)(rng() % n));
}
