#include <bits/stdc++.h>
using namespace std;
// Height, sum of subtree sizes and sum of (depth + 1) on trees of 100000 nodes; the two sums are always equal.
int main() {
    const int n = 100000;
    mt19937_64 rng(13);
    printf("| shape (100000 nodes) | height = deepest recursion needed | sum of subtree sizes | sum of (depth + 1) | equal |\n|:---|---:|---:|---:|:---|\n");
    for (int kind = 0; kind < 4; ++kind) {
        vector<int> parent(n + 1, 0), depth(n + 1, 0);
        for (int v = 2; v <= n; ++v) {
            parent[v] = kind == 0 ? v - 1 : kind == 1 ? 1 : kind == 2 ? 1 + (int)(rng() % (v - 1)) : v / 2;
            depth[v] = depth[parent[v]] + 1;
        }
        const char* name = kind == 0 ? "path" : kind == 1 ? "star, root in the middle" : kind == 2 ? "random" : "complete binary tree";
        vector<long long> size(n + 1, 1);
        for (int v = n; v >= 2; --v) size[parent[v]] += size[v];     // parents are smaller than children here
        long long a = 0, b = 0; int h = 0;
        for (int v = 1; v <= n; ++v) { a += size[v]; b += depth[v] + 1; h = max(h, depth[v]); }
        printf("| %s | %d | %lld | %lld | %s |\n", name, h, a, b, a == b ? "yes" : "NO");
    }
}
