// Is it a tree? Contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // [region snippet]
    vector<int> queue = {1};
    vector<char> seen(n + 1, 0);
    seen[1] = 1;
    for (size_t head = 0; head < queue.size(); ++head)
        for (int w : adj[queue[head]])
            if (!seen[w]) { seen[w] = 1; queue.push_back(w); }
    bool tree = m == n - 1 && (int)queue.size() == n;
    // [endregion]
    puts(tree ? "YES" : "NO");
}
