#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// the k smallest walk lengths from s to t in a directed graph with positive weights
vector<ll> kShortest(const vector<vector<pair<int, ll>>>& g, int s, int t, int k) {
    vector<int> popped(g.size(), 0);                            // how often each node was taken
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    pq.push({0, s});
    vector<ll> answer;
    while (!pq.empty() && (int)answer.size() < k) {
        auto [d, v] = pq.top();
        pq.pop();
        if (popped[v] == k) continue;                           // its k best lengths are already known
        ++popped[v];
        if (v == t) answer.push_back(d);
        for (auto [to, w] : g[v])
            if (popped[to] < k) pq.push({d + w, to});
    }
    while ((int)answer.size() < k) answer.push_back(-1);
    return answer;
}
// [endregion]
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<pair<int, ll>>> g(n);
    while (m--) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    for (ll d : kShortest(g, 0, n - 1, k)) cout << d << " ";
    cout << "\n";
}
