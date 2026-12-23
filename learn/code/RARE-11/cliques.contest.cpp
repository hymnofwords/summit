#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
// [region snippet]
// h[S] = sum over T inside S of f[T] * g[S without T], modulo MOD. f and g have size 2^n
vector<int> subsetConvolution(const vector<int>& f, const vector<int>& g) {
    int size = f.size(), n = __builtin_ctz(size);
    vector<vector<int>> a(n + 1, vector<int>(size, 0)), b = a;
    for (int s = 0; s < size; ++s) {                 // put each value in the layer of its set size
        int k = __builtin_popcount(s);
        a[k][s] = f[s], b[k][s] = g[s];
    }
    auto zeta = [&](vector<int>& v) {                // v[S] becomes the sum of v over all subsets of S
        for (int bit = 1; bit < size; bit <<= 1)
            for (int s = 0; s < size; ++s)
                if (s & bit) v[s] = (v[s] + v[s ^ bit]) % MOD;
    };
    auto mobius = [&](vector<int>& v) {              // the inverse of zeta
        for (int bit = 1; bit < size; bit <<= 1)
            for (int s = 0; s < size; ++s)
                if (s & bit) v[s] = (v[s] - v[s ^ bit] + MOD) % MOD;
    };
    for (int k = 0; k <= n; ++k) zeta(a[k]), zeta(b[k]);
    vector<int> h(size, 0), c(size);
    for (int k = 0; k <= n; ++k) {
        fill(c.begin(), c.end(), 0);
        for (int i = 0; i <= k; ++i)                 // sizes must add up to k
            for (int s = 0; s < size; ++s) c[s] = (c[s] + (ll)a[i][s] * b[k - i][s]) % MOD;
        mobius(c);
        for (int s = 0; s < size; ++s)
            if (__builtin_popcount(s) == k) h[s] = c[s];   // only this layer of c is meaningful
    }
    return h;
}
// number of ways to split the vertex set into cliques; adj[v] is the neighbour mask of v
int cliquePartitions(const vector<int>& adj) {
    int n = adj.size();
    vector<int> clique(1 << n, 0);
    for (int s = 1; s < (1 << n); ++s) {
        int v = __builtin_ctz(s), rest = s & (s - 1);
        clique[s] = (rest == 0 || (clique[rest] && (adj[v] & rest) == rest));
    }
    vector<int> ways{1};                             // ways[S] for S inside the first i vertices
    for (int i = 0; i < n; ++i) {
        // the block holding vertex i is {i} plus T, the other blocks cover S without T
        vector<int> withI(clique.begin() + (1 << i), clique.begin() + (2 << i));
        vector<int> fresh = subsetConvolution(ways, withI);
        ways.insert(ways.end(), fresh.begin(), fresh.end());
    }
    return ways.back();
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> adj(n, 0);
    while (m--) {
        int a, b;
        cin >> a >> b;
        adj[a] |= 1 << b, adj[b] |= 1 << a;
    }
    cout << cliquePartitions(adj) << "\n";
}
