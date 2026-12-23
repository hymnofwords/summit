#include <bits/stdc++.h>
using namespace std;
// Cost of find on a chain: how many parent links are followed in total?
// The chain is parent[i] = i + 1 for i < n, so city 1 is n - 1 links away from the root.
static long long hops;
int findPlain(vector<int>& p, int x) { while (p[x] != x) x = p[x], ++hops; return x; }
int findFull(vector<int>& p, int x) {
    int r = x;
    while (p[r] != r) r = p[r], ++hops;
    while (p[x] != r && x != r) { int nx = p[x]; p[x] = r; x = nx; }
    return r;
}
int findHalving(vector<int>& p, int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; ++hops; } return x; }
int main() {
    printf("| cities n | calls | no compression | full compression | path halving |\n|---:|:---|---:|---:|---:|\n");
    for (int n : {1000, 10000, 30000}) {
        for (int mode = 0; mode < 2; ++mode) {
            long long res[3];
            for (int variant = 0; variant < 3; ++variant) {
                vector<int> p(n + 1);
                for (int i = 1; i <= n; ++i) p[i] = i < n ? i + 1 : n;
                hops = 0;
                for (int i = 1; i <= n; ++i) {
                    int x = mode == 0 ? 1 : i;              // mode 0: find(1) n times; mode 1: find(1), find(2), ..., find(n)
                    if (variant == 0) findPlain(p, x);
                    else if (variant == 1) findFull(p, x);
                    else findHalving(p, x);
                }
                res[variant] = hops;
            }
            printf("| %d | %s | %lld | %lld | %lld |\n", n, mode == 0 ? "find(1) n times" : "find(1) ... find(n)", res[0], res[1], res[2]);
        }
    }
}
