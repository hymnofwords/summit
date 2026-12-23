#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region labels]
// label the tasks 1..n along the arrows so that task 0 gets the smallest possible label, then task 1, and so on
vector<int> smallestLabels(const vector<vector<int>>& in, vector<int> out) {
    int n = (int)in.size();
    priority_queue<int> ready;                        // tasks that nobody unlabelled waits for
    for (int v = 0; v < n; ++v) if (out[v] == 0) ready.push(v);
    vector<int> label(n);
    for (int next = n; !ready.empty(); --next) {
        int v = ready.top();
        ready.pop();
        label[v] = next;
        for (int u : in[v]) if (--out[u] == 0) ready.push(u);
    }
    return label;
}
// [endregion]
// [region reduce]
// number of arrows that remain when every arrow replaced by a detour is removed
int neededArrows(const vector<vector<int>>& adj, const vector<int>& order) {
    int n = (int)adj.size(), kept = 0;
    vector<int> place(n);
    for (int i = 0; i < n; ++i) place[order[i]] = i;
    vector<bitset<2000>> reach(n);                    // reach[v]: everything behind v so far
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        vector<int> to = adj[v];
        sort(to.begin(), to.end(), [&](int a, int b) { return place[a] < place[b]; });
        for (int u : to)                              // nearest targets first
            if (!reach[v][u]) ++kept, reach[v] |= reach[u], reach[v][u] = 1;   // no detour leads to u
    }
    return kept;
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n), in(n);
    vector<int> out(n, 0), degree(n, 0), order;
    while (m--) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b), in[b].push_back(a), ++out[a], ++degree[b];
    }
    for (int v = 0; v < n; ++v) if (degree[v] == 0) order.push_back(v);
    for (int i = 0; i < (int)order.size(); ++i)
        for (int u : adj[order[i]]) if (--degree[u] == 0) order.push_back(u);
    for (int x : smallestLabels(in, out)) cout << x << " ";
    cout << "\n" << neededArrows(adj, order) << "\n";
}
