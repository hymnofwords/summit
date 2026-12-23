#include <bits/stdc++.h>
using namespace std;
// How tall can a union-find tree get when find never compresses paths?
// Three ways to join two sets: always hang the first root under the second ("naive"), the smaller under the larger ("size"),
// and the lower rank under the higher ("rank"). Three orders of joins.
struct Forest {
    int mode; vector<int> p, sz, rk;
    Forest(int n, int m) : mode(m), p(n + 1), sz(n + 1, 1), rk(n + 1, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) x = p[x]; return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (mode == 1 && sz[a] < sz[b]) swap(a, b);
        if (mode == 2 && rk[a] < rk[b]) swap(a, b);
        if (mode == 0) swap(a, b);                          // the root of the first set goes under the second
        p[b] = a; sz[a] += sz[b];
        if (mode == 2 && rk[a] == rk[b]) ++rk[a];
    }
    int height() {                                          // depth of every item, each computed once by climbing to a known depth
        int n = (int)p.size() - 1, h = 0;
        vector<int> depth(n + 1, -1);
        for (int x = 1; x <= n; ++x) {
            vector<int> path;
            int y = x;
            while (depth[y] < 0 && p[y] != y) path.push_back(y), y = p[y];
            if (depth[y] < 0) depth[y] = 0;                  // a root
            for (int i = (int)path.size() - 1; i >= 0; --i) depth[path[i]] = depth[p[path[i]]] + 1;
            h = max(h, depth[x]);
        }
        return h;
    }
};
int main() {
    mt19937 rng(5);
    printf("| cities n | order of joins | naive | by size | by rank | log2 n |\n|---:|:---|---:|---:|---:|---:|\n");
    for (int n : {1024, 8192, 32768}) {
        for (int pat = 0; pat < 3; ++pat) {
            int h[3];
            for (int mode = 0; mode < 3; ++mode) {
                Forest f(n, mode);
                if (pat == 0) for (int i = 1; i < n; ++i) f.unite(i, i + 1);                           // chain order
                else if (pat == 1) for (int i = 0; i < 2 * n; ++i) f.unite(1 + rng() % n, 1 + rng() % n); // random pairs
                else for (int step = 1; step < n; step *= 2) for (int i = 1; i + step <= n; i += 2 * step) f.unite(i, i + step); // balanced pairing
                h[mode] = f.height();
            }
            printf("| %d | %s | %d | %d | %d | %d |\n", n, pat == 0 ? "chain: (1,2), (2,3), ..." : pat == 1 ? "random pairs" : "balanced pairing", h[0], h[1], h[2], (int)round(log2(n)));
        }
    }
}
