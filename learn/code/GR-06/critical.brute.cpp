// Brute force: walk every path from a task with no requirement to a task nothing waits for; the project length is the longest total, and a task is critical if it lies on a path with that total.
#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<long long> d;
vector<vector<int>> after;
vector<int> hasPrev;
long long best = 0;
vector<int> path;
set<int> critical;
void walk(int u, long long sum, bool mark) {
    path.push_back(u);
    sum += d[u];
    if (after[u].empty()) {
        if (!mark) best = max(best, sum);
        else if (sum == best) critical.insert(path.begin(), path.end());
    }
    for (int v : after[u]) walk(v, sum, mark);
    path.pop_back();
}
int main() {
    cin >> n >> m;
    d.assign(n + 1, 0);
    for (int v = 1; v <= n; ++v) cin >> d[v];
    after.assign(n + 1, {});
    hasPrev.assign(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        after[a].push_back(b);
        hasPrev[b] = 1;
    }
    for (int pass = 0; pass < 2; ++pass)
        for (int v = 1; v <= n; ++v)
            if (!hasPrev[v]) walk(v, 0, pass == 1);
    cout << best << " " << critical.size() << "\n";
}
