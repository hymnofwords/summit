#include <bits/stdc++.h>
using namespace std;
// Rounds of Boruvka: random graphs against a path built so that every round only pairs up the groups.
struct E { int a, b; long long w; };
int rounds(int n, const vector<E>& e) {
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int groups = n, r = 0;
    while (groups > 1) {
        vector<int> best(n + 1, -1);
        for (int i = 0; i < (int)e.size(); ++i) {
            int x = find(e[i].a), y = find(e[i].b);
            if (x == y) continue;
            for (int g : {x, y})
                if (best[g] < 0 || e[i].w < e[best[g]].w) best[g] = i;
        }
        for (int g = 1; g <= n; ++g)
            if (best[g] >= 0) {
                int x = find(e[best[g]].a), y = find(e[best[g]].b);
                if (x != y) p[x] = y, --groups;
            }
        ++r;
    }
    return r;
}
int main() {
    mt19937_64 rng(20270403);
    printf("| towns | graph | rounds | log2 of towns (rounded up) |\n|---:|:---|---:|---:|\n");
    for (int k : {6, 8, 10, 12, 14}) {
        int n = 1 << k;
        vector<E> r;
        for (int v = 2; v <= n; ++v) r.push_back({v, 1 + (int)(rng() % (v - 1)), (long long)(rng() % 1000000)});
        while ((int)r.size() < 3 * n) r.push_back({1 + (int)(rng() % n), 1 + (int)(rng() % n), (long long)(rng() % 1000000)});
        printf("| %d | random, 3 roads per town | %d | %d |\n", n, rounds(n, r), k);
        vector<E> path;
        for (int i = 1; i < n; ++i) path.push_back({i, i + 1, 1 + __builtin_ctz(i)});   // cost grows with the number of trailing zeros of i
        printf("| %d | path with ruler costs | %d | %d |\n", n, rounds(n, path), k);
    }
}
