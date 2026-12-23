// Reachability in a directed graph, contest version: an explicit stack, so a chain of 10^5 nodes cannot overflow recursion.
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
    }
    // [region snippet]
    vector<char> seen(n + 1, 0);
    vector<int> stack = {1};
    seen[1] = 1;
    int reached = 0, largest = 0;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        ++reached;
        largest = max(largest, v);
        for (int w : adj[v])
            if (!seen[w]) { seen[w] = 1; stack.push_back(w); }       // mark when pushed: each node enters once
    }
    // [endregion]
    printf("%d %d\n", reached, largest);
}
