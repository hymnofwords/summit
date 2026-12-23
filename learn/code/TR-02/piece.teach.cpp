// Best group, teaching version: pick exactly k towns that stay connected through roads between them, with the largest total value.
// Input: n and k, then n values, then n - 1 lines a b.
// Output: the largest total value of a connected group of exactly k towns.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
const long long NONE = -(1LL << 60);

// group[v][j] = best total of a connected group of exactly j towns that lies inside the subtree of v and contains v.
// The vector of v has only min(size of the subtree, k) + 1 entries, which keeps the merging cheap.
long long bestGroup(int n, int k, const vector<long long>& value, const vector<vector<int>>& g) {
    vector<int> parent(n + 1, 0), order = {1};
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : g[order[i]])
            if (v != parent[order[i]]) parent[v] = order[i], order.push_back(v);
    vector<vector<long long>> group(n + 1);
    long long best = NONE;
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        vector<long long> cur = {NONE, value[v]};           // only v itself so far: one town
        for (int c : g[v]) {
            if (c == parent[v]) continue;
            const vector<long long>& kid = group[c];
            int top = min((int)cur.size() - 1 + (int)kid.size() - 1, k);
            vector<long long> merged(top + 1, NONE);
            for (int a = 1; a < (int)cur.size(); ++a) {
                merged[a] = max(merged[a], cur[a]);         // take nothing from this child
                for (int b = 1; b < (int)kid.size() && a + b <= k; ++b)
                    if (cur[a] > NONE && kid[b] > NONE) merged[a + b] = max(merged[a + b], cur[a] + kid[b]);
            }
            cur = merged;
            vector<long long>().swap(group[c]);             // free the child's table
        }
        if ((int)cur.size() > k) best = max(best, cur[k]);
        group[v] = cur;
    }
    return best;
}
// [endregion]

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> value(n + 1);
    for (int v = 1; v <= n; ++v) cin >> value[v];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << bestGroup(n, k, value, g) << "\n";
}
