// Friend groups, contest version: one pass over the people, a queue for each new group.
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
    vector<char> seen(n + 1, 0);
    int biggest = 0, alone = 0;
    for (int s = 1; s <= n; ++s) {
        if (seen[s]) continue;                                    // already inside an earlier group
        vector<int> queue = {s};
        seen[s] = 1;
        for (size_t head = 0; head < queue.size(); ++head)
            for (int w : adj[queue[head]])
                if (!seen[w]) { seen[w] = 1; queue.push_back(w); }
        biggest = max(biggest, (int)queue.size());
        if (queue.size() == 1) ++alone;
    }
    // [endregion]
    printf("%d %d\n", biggest, alone);
}
