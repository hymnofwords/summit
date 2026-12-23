#include <bits/stdc++.h>
using namespace std;
// Cost of the climbing method for "first shared boss": steps per query (marks on u's chain plus the climb from v).
int main() {
    const int n = 100000, q = 1000;
    mt19937_64 rng(5);
    printf("| shape (100000 nodes, 1000 random queries) | average depth of a node | average steps per query | largest steps in one query |\n|:---|---:|---:|---:|\n");
    for (int kind = 0; kind < 4; ++kind) {
        vector<int> parent(n + 1, 0), depth(n + 1, 0);
        string name;
        for (int v = 2; v <= n; ++v) {
            parent[v] = kind == 0 ? v - 1 : kind == 1 ? 1 + (int)(rng() % (v - 1)) : kind == 2 ? v / 2 : max(1, v - 1 - (int)(rng() % 3));
            depth[v] = depth[parent[v]] + 1;
        }
        name = kind == 0 ? "path" : kind == 1 ? "random (parent is a random earlier node)" : kind == 2 ? "complete binary tree" : "long and thin (parent is one of the last three)";
        vector<int> mark(n + 1, 0);
        long long total = 0; int worst = 0;
        double avgDepth = 0; for (int v = 1; v <= n; ++v) avgDepth += depth[v]; avgDepth /= n;
        for (int i = 1; i <= q; ++i) {
            int u = 1 + (int)(rng() % n), v = 1 + (int)(rng() % n), steps = 0;
            for (int x = u; x != 0; x = parent[x]) { mark[x] = i; ++steps; }
            int x = v; ++steps;
            while (mark[x] != i) { x = parent[x]; ++steps; }
            total += steps; worst = max(worst, steps);
        }
        printf("| %s | %.1f | %.1f | %d |\n", name.c_str(), avgDepth, (double)total / q, worst);
    }
}
