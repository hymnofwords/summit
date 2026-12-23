// Brute force: a cable lies on the loop exactly when the network stays connected without it; the loop rooms are the ends of those cables.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> e(n);
    for (auto& x : e) cin >> x.first >> x.second;
    set<int> rooms;
    for (int skip = 0; skip < n; ++skip) {
        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < n; ++i) if (i != skip) { adj[e[i].first].push_back(e[i].second); adj[e[i].second].push_back(e[i].first); }
        vector<char> seen(n + 1, 0);
        vector<int> st = {1};
        seen[1] = 1;
        int count = 1;
        while (!st.empty()) { int v = st.back(); st.pop_back(); for (int w : adj[v]) if (!seen[w]) { seen[w] = 1; ++count; st.push_back(w); } }
        if (count == n) { rooms.insert(e[skip].first); rooms.insert(e[skip].second); }
    }
    cout << rooms.size() << "\n";
    bool first = true;
    for (int v : rooms) { cout << (first ? "" : " ") << v; first = false; }
    cout << "\n";
}
