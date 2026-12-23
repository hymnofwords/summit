#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Arc { int u, v; ll cap, flow; };
// "INVALID", or the value of the flow and whether the residual graph still has a path from s to t
pair<bool, ll> inspect(int n, const vector<Arc>& arcs, int s, int t, bool& improvable) {
    vector<ll> net(n, 0);                                        // flow out minus flow in
    vector<vector<int>> residual(n);
    for (auto& a : arcs) {
        if (a.flow < 0 || a.flow > a.cap) return {false, 0};
        net[a.u] += a.flow, net[a.v] -= a.flow;
        if (a.flow < a.cap) residual[a.u].push_back(a.v);        // room to push more
        if (a.flow > 0) residual[a.v].push_back(a.u);            // flow that can be taken back
    }
    for (int x = 0; x < n; ++x)
        if (x != s && x != t && net[x] != 0) return {false, 0};
    vector<bool> seen(n, false);
    vector<int> stack{s};
    seen[s] = true;
    while (!stack.empty()) {
        int x = stack.back();
        stack.pop_back();
        for (int y : residual[x])
            if (!seen[y]) seen[y] = true, stack.push_back(y);
    }
    improvable = seen[t];
    return {true, net[s]};
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<Arc> arcs(m);
    for (auto& [u, v, c, f] : arcs) cin >> u >> v >> c >> f, --u, --v;
    bool improvable = false;
    auto [ok, value] = inspect(n, arcs, 0, n - 1, improvable);
    if (!ok) cout << "INVALID\n";
    else cout << (improvable ? "IMPROVABLE " : "MAXIMUM ") << value << "\n";
}
