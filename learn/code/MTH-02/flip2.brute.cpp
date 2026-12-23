#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        int n = s.size();
        int start = 0;
        for (int i = 0; i < n; ++i) if (s[i] == 'T') start |= 1 << i;
        vector<int> dist(1 << n, -1);                      // breadth-first search over all states
        queue<int> q;
        dist[start] = 0;
        q.push(start);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = 0; i + 1 < n; ++i) {
                int v = u ^ (3 << i);
                if (dist[v] < 0) { dist[v] = dist[u] + 1; q.push(v); }
            }
        }
        cout << dist[0] << "\n";
    }
}
