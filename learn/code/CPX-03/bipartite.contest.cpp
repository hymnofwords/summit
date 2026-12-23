#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// largest matching between left vertices 0..L-1 and right vertices 0..R-1 (augmenting paths).
// By Konig's theorem this is also the smallest vertex cover of a bipartite graph.
int matching(int L, int R, const vector<vector<int>>& g) {
    vector<int> mate(R, -1);
    int size = 0;
    for (int s = 0; s < L; ++s) {
        vector<bool> seen(R, false);
        function<bool(int)> augment = [&](int u) {
            for (int v : g[u]) {
                if (seen[v]) continue;
                seen[v] = true;
                if (mate[v] < 0 || augment(mate[v])) { mate[v] = u; return true; }
            }
            return false;
        };
        size += augment(s);
    }
    return size;
}
// [endregion]
int main() {
    int L, R, m;
    cin >> L >> R >> m;
    vector<vector<int>> g(L);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a - 1].push_back(b - 1);
    }
    int k = matching(L, R, g);
    cout << k << " " << L + R - k << "\n";   // smallest cover, largest independent set
}
