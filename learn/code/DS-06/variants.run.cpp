#include <bits/stdc++.h>
using namespace std;
// Average number of parent links followed per find, over a mixed sequence of unite and find calls.
// "link" = how roots are joined (arbitrary or by size); "compress" = whether find flattens the path.
struct F {
    bool bySize, compress; vector<int> p, sz; long long hops = 0, finds = 0;
    F(int n, bool s, bool c) : bySize(s), compress(c), p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) {
        ++finds;
        int r = x;
        while (p[r] != r) r = p[r], ++hops;
        if (compress) while (p[x] != r && x != r) { int nx = p[x]; p[x] = r; x = nx; }
        return r;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (bySize && sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};
int main() {
    mt19937 rng(11);
    printf("| cities n | operations | link by | compression | links followed per find |\n|---:|:---|:---|:---|---:|\n");
    for (int n : {20000, 1000000}) {
        for (int pat = 0; pat < 2; ++pat) {
            for (int v = 0; v < 4; ++v) {
                bool s = v & 1, c = v & 2;
                if (n > 20000 && !s && !c) continue;           // the slowest variant is skipped for big n
                if (n > 20000 && pat == 0 && !s && !c) continue;
                if (n > 20000 && !s && !c) continue;
                F f(n, s, c);
                if (pat == 0) {                               // chain order, then a find from every city
                    for (int i = 1; i < n; ++i) f.unite(i + 1, i);       // each new city becomes the root above the old set
                    for (int i = 1; i <= n; ++i) f.find(i);
                } else {                                      // random: n unites and n finds in random order
                    for (int i = 0; i < n; ++i) { f.unite(1 + rng() % n, 1 + rng() % n); f.find(1 + rng() % n); }
                }
                printf("| %d | %s | %s | %s | %.2f |\n", n, pat == 0 ? "chain unites, then n finds" : "random unites and finds", s ? "size" : "arbitrary", c ? "yes" : "no", (double)f.hops / f.finds);
            }
        }
    }
}
