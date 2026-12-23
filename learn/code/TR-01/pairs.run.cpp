#include <bits/stdc++.h>
using namespace std;
// Sum of all pairwise distances by the edge method, on trees of 100000 nodes (64-bit needed).
int main() {
    const int n = 100000;
    mt19937_64 rng(17);
    printf("| shape (100000 nodes) | sum of distances | average distance of a pair | pairs that cross the busiest edge |\n|:---|---:|---:|---:|\n");
    for (int kind = 0; kind < 4; ++kind) {
        vector<int> parent(n + 1, 0);
        for (int v = 2; v <= n; ++v)
            parent[v] = kind == 0 ? v - 1 : kind == 1 ? 1 : kind == 2 ? 1 + (int)(rng() % (v - 1)) : v / 2;
        const char* name = kind == 0 ? "path" : kind == 1 ? "star" : kind == 2 ? "random" : "complete binary tree";
        vector<long long> size(n + 1, 1);
        for (int v = n; v >= 2; --v) size[parent[v]] += size[v];
        long long total = 0, busiest = 0;
        for (int v = 2; v <= n; ++v) { long long c = size[v] * (n - size[v]); total += c; busiest = max(busiest, c); }
        printf("| %s | %lld | %.2f | %lld |\n", name, total, (double)total / ((double)n * (n - 1) / 2), busiest);
    }
}
