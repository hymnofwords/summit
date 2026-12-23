// Brute force: a cable lies on a loop exactly when its ends stay connected after the cable is removed.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& x : e) cin >> x.first >> x.second;
    bool found = false;
    for (int skip = 0; skip < m && !found; ++skip) {
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < m; ++i) if (i != skip) { adj[e[i].first].push_back(e[i].second); adj[e[i].second].push_back(e[i].first); }
        vector<char> seen(n + 1, 0);
        vector<int> st = {e[skip].first};
        seen[e[skip].first] = 1;
        while (!st.empty()) { int v = st.back(); st.pop_back(); for (int w : adj[v]) if (!seen[w]) { seen[w] = 1; st.push_back(w); } }
        if (seen[e[skip].second]) found = true;
    }
    cout << (found ? "YES" : "NO") << "\n";
}
