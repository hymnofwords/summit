#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    ll avg = accumulate(a.begin(), a.end(), 0LL) / n;
    map<vector<ll>, int> dist{{a, 0}};
    queue<vector<ll>> q;
    q.push(a);
    vector<ll> goal(n, avg);
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        if (v == goal) break;
        for (int i = 0; i + 1 < n; ++i)
            for (int dir : {1, -1}) {
                auto w = v;
                w[i] -= dir, w[i + 1] += dir;
                if (w[i] < 0 || w[i + 1] < 0 || dist.count(w)) continue;
                dist[w] = dist[v] + 1;
                q.push(w);
            }
    }
    cout << dist[goal] << "\n";
}
