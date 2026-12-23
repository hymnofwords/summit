// Visit order of a depth-first search, contest version: an explicit stack and one pointer per node.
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
    for (auto& list : adj) sort(list.begin(), list.end());
    // [region snippet]
    vector<char> seen(n + 1, 0);
    vector<int> next(n + 1, 0), stack = {1}, entered = {1}, finished;
    seen[1] = 1;
    while (!stack.empty()) {
        int v = stack.back();
        if (next[v] < (int)adj[v].size()) {                       // the next neighbour of v that was not looked at yet
            int w = adj[v][next[v]++];
            if (!seen[w]) { seen[w] = 1; entered.push_back(w); stack.push_back(w); }
        } else {                                                  // nothing left: v is finished and we step back
            finished.push_back(v);
            stack.pop_back();
        }
    }
    // [endregion]
    for (size_t i = 0; i < entered.size(); ++i) printf("%d%c", entered[i], i + 1 < entered.size() ? ' ' : '\n');
    for (size_t i = 0; i < finished.size(); ++i) printf("%d%c", finished[i], i + 1 < finished.size() ? ' ' : '\n');
}
