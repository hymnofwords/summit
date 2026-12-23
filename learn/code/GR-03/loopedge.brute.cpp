// Brute force: for every new cable, list the simple routes between its ends by exhaustive depth-first search.
#include <bits/stdc++.h>
using namespace std;
int n;
vector<vector<int>> adj;
vector<int> cur, found;
vector<char> on;
void go(int v, int to) {
    if (!found.empty()) return;
    cur.push_back(v); on[v] = 1;
    if (v == to) found = cur;
    else for (int w : adj[v]) if (!on[w]) go(w, to);
    cur.pop_back(); on[v] = 0;
}
int main() {
    int m;
    cin >> n >> m;
    adj.assign(n + 1, {});
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        found.clear(); cur.clear(); on.assign(n + 1, 0);
        go(a, b);
        if (!found.empty()) {
            cout << found.size() << "\n";
            for (size_t j = 0; j < found.size(); ++j) cout << found[j] << (j + 1 < found.size() ? " " : "\n");
            return 0;
        }
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    cout << -1 << "\n";
}
