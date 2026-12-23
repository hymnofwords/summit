// Two-colourings, contest version: a queue, and the clash test is done when an edge is looked at.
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
    const long long MOD = 998244353;
    vector<int> colour(n + 1, -1);
    long long ways = 1;
    bool ok = true;
    for (int s = 1; s <= n && ok; ++s) {
        if (colour[s] != -1) continue;
        colour[s] = 0;
        ways = ways * 2 % MOD;
        vector<int> queue = {s};
        for (size_t head = 0; head < queue.size() && ok; ++head)
            for (int w : adj[queue[head]]) {
                if (colour[w] == -1) { colour[w] = colour[queue[head]] ^ 1; queue.push_back(w); }
                else if (colour[w] == colour[queue[head]]) { ok = false; break; }
            }
    }
    // [endregion]
    printf("%lld\n", ok ? ways : 0LL);
}
