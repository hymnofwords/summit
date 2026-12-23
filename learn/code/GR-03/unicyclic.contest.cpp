// The one extra cable, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> adj(n + 1);
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b); adj[b].push_back(a);
        ++deg[a]; ++deg[b];
    }
    // [region snippet]
    vector<int> q;
    vector<char> gone(n + 1, 0);
    for (int v = 1; v <= n; ++v) if (deg[v] == 1) q.push_back(v);
    for (size_t h = 0; h < q.size(); ++h) {
        gone[q[h]] = 1;
        for (int w : adj[q[h]]) if (!gone[w] && --deg[w] == 1) q.push_back(w);
    }
    // [endregion]
    vector<int> rooms;
    for (int v = 1; v <= n; ++v) if (!gone[v]) rooms.push_back(v);
    printf("%d\n", (int)rooms.size());
    for (size_t i = 0; i < rooms.size(); ++i) printf("%d%c", rooms[i], i + 1 < rooms.size() ? ' ' : '\n');
}
