// Same group or not, contest version: breadth-first labelling and a comparison per question.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    // [region snippet]
    vector<int> label(n + 1, 0);
    int groups = 0;
    for (int s = 1; s <= n; ++s) {
        if (label[s]) continue;
        label[s] = ++groups;
        vector<int> queue = {s};
        for (size_t head = 0; head < queue.size(); ++head)
            for (int w : adj[queue[head]])
                if (!label[w]) { label[w] = groups; queue.push_back(w); }
    }
    // a question is then answered by:  label[a] == label[b]
    // [endregion]
    while (q--) {
        int a, b;
        scanf("%d %d", &a, &b);
        puts(label[a] == label[b] ? "YES" : "NO");
    }
}
